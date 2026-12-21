#pragma once

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/parallel/lbm_omp.hpp>

#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/grid_topology.hpp>

#include <lbm/equilibrium/concepts.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/solver/detail/collision_step.hpp>

#include <lbm/bcs/concepts.hpp>

#include <lbm/domain/domain.hpp>

#include <lbm/convergence/concepts.hpp>
#include <lbm/convergence/convergence_group.hpp>

#include <lbm/moments/initial_macro_state.hpp>


namespace lbm::solver {

    template <
        velocity::VelocitySet                               VS,
        grid::Layout<VS::D>                                 L,
        equilibrium::EquilibriumPolicy                      EqPolicy,
        forcing::ForcingScheme<VS>                          Force,
        collision::CollisionalOperator<VS, Force, EqPolicy> CollOp,
        bcs::DynamicBC                                      DynBCs
    >
    class MonophaseSolver{
        public:
            template <grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D>  U0>
            explicit MonophaseSolver(
                domain::Domain<VS, L, DynBCs>& dom,
                EqPolicy eq_policy, CollOp collisional_operator, Force forcing_scheme,
                const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state
            ) noexcept :
                domain_{dom},
                collision_step_{
                    std::move(eq_policy),
                    std::move(collisional_operator),
                    std::move(forcing_scheme),
                    domain_.populations(),
                    domain_.macroState()
                },
                parallel_run_{domain_.computationalVolume() > parallelize_threshold_} {
                    initializePopulations(initial_macro_state);
                    initializeMacroState(initial_macro_state);
                    tbx::io::print("Computational Volume: ", domain_.computationalVolume(), ".");
                    if (tbx::parallel::kOmpEnabled)
                        tbx::io::print("OpenMP: ", parallel_run_ ? "enabled" : "disabled", ".");
                }


            Iteration advance(Iteration n_steps) noexcept {
                LBM_OMP(omp parallel if(parallel_run_))
                {
                    for (Iteration it = 1; it <= n_steps; ++it)
                    step();
                }
                return n_steps;
            }
            

            template <convergence::CheckableCriterion C>
            Iteration solve(C& convergence_handler, Iteration max_it) noexcept {
                bool converged    = false;
                Iteration reached = max_it;
                LBM_OMP(omp parallel if(parallel_run_))
                {
                    for(Iteration it = 1; it <= max_it && !converged; ++it) {
                        step();
                        LBM_OMP(omp single)
                        if(convergence_handler.checkConvergence(it)) {
                            tbx::io::print("Converged reached at iteration: ", it);
                            converged = true;
                            reached   = it;
                        }
                    }
                }
                return reached;
            }


            [[nodiscard]] const domain::Domain<VS, L, DynBCs>& domain() const noexcept { return domain_; }


        private:
            inline static constexpr BufferSize parallelize_threshold_ = BufferSize(120000);
            domain::Domain<VS, L, DynBCs>& domain_;
            detail::CollisionStep<VS, EqPolicy, Force, CollOp>  collision_step_;
            const bool parallel_run_;

            void step() noexcept {
                LBM_OMP(omp single)
                domain_.macroState().swapVelocityBuffers();

                collisionStep();

                LBM_OMP(omp single)
                domain_.populations().swapBuffers();

                streamingStep();

                LBM_OMP(omp single)
                { 
                    domain_.applyDynamicBcs();
                    domain_.populations().swapBuffers();
                }
            }

            void collisionStep() noexcept {
                LBM_OMP(omp for schedule(static))
                for(Index idx : domain_.topology().fluid_nodes)
                    collision_step_.collide(idx);
            }

            void streamingStep() noexcept {
                LBM_OMP(omp for schedule(static))
                for (const grid::StreamingLink& link : domain_.topology().streaming_links)
                    domain_.populations().f_new(link.target.idx, link.target.q) = domain_.populations().f(link.source.idx, link.source.q); 
            }

            

            template <grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
            void initializePopulations(const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state) noexcept {
                for (Index idx : domain_.topology().fluid_nodes) {
                    const Coords<VS::D>      coords = domain_.layout().idxToCoords(idx);
                    const Populations<VS::Q> f_eq_0 = collision_step_.computeInitialEquilibriumDistribution(
                        initial_macro_state.rho0(coords),
                        initial_macro_state.u0(coords)
                    );
                    domain_.populations().initialize(idx, f_eq_0);
                }    
            }

            template <grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
            void initializeMacroState(const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state) noexcept {
                for (Index idx : domain_.topology().fluid_nodes) {
                    const Coords<VS::D> coords = domain_.layout().idxToCoords(idx);
                    domain_.macroState().initialize(
                        idx,
                        initial_macro_state.rho0(coords),
                        initial_macro_state.u0(coords)
                    );
                }     
            }

    };
} // namespace lbm::solver

