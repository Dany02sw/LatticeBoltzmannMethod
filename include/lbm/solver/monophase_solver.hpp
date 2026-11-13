#pragma once

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>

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

#include <lbm/linalg/operators/elementwise/sum.hpp>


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
                } {
                    initializePopulations(initial_macro_state);
                    initializeMacroState(initial_macro_state);
                }


            void advance(Iteration n_steps) noexcept {
                for (Iteration it = 1; it <= n_steps; ++it)
                    step();
            }
            

            template <convergence::CheckableCriterion C>
            void solve(C& convergence_handler, Iteration max_it) noexcept {
                for(Iteration it = 1; it <= max_it; ++it) {
                    step();
                    if(convergence_handler.checkConvergence(it)) {
                        tbx::io::print("Converged reached at iteration: ", it);
                        break;
                    }
                }
            }


            [[nodiscard]] const domain::Domain<VS, L, DynBCs>& domain() const noexcept { return domain_; }


        private:
            domain::Domain<VS, L, DynBCs>& domain_;
            detail::CollisionStep<VS, EqPolicy, Force, CollOp>  collision_step_;

            void step() noexcept {
                domain_.macroState().swapVelocityBuffers();
                collisionStep();
                domain_.populations().swapBuffers();
                streamingStep();
                domain_.applyDynamicBcs();
                domain_.populations().swapBuffers();
            }

            void collisionStep() noexcept {
                for(Index idx : domain_.topology().fluid_nodes)
                    collision_step_.collide(idx);
            }

            void streamingStep() noexcept {
                for (const grid::StreamingLink& link : domain_.topology().streaming_links)
                    domain_.populations().f_new(link.target.idx, link.target.q) = domain_.populations().f(link.source.idx, link.source.q); 
            }

            

            template <grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
            void initializePopulations(const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state) noexcept {
                for (Index idx = 0; idx < domain_.layout().gridVolume(); ++idx) {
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

