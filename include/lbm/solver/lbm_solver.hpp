#pragma once

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>

#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/utils/compute_fluid_nodes.hpp>
#include <lbm/grid/utils/compute_streaming_links.hpp>

#include <lbm/equilibrium/concepts.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/solver/detail/collision_step.hpp>

#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/domain_bcs.hpp>

#include <lbm/convergence/concepts.hpp>
#include <lbm/convergence/convergence_group.hpp>

#include <lbm/moments/initial_macro_state.hpp>

#include <lbm/linalg/operators/elementwise/sum.hpp>


namespace lbm::solver {
    template <
        velocity::VelocitySet              VS,
        grid::Layout<VS::D>                L,
        equilibrium::EquilibriumPolicy     EqPolicy,
        collision::CollisionalOperator<VS> CollOp,
        force::ForcingScheme<VS>           Force,
        bcs::BoundaryConditionSet<VS::D>   BCs,
        convergence::CheckableCriterion    Convergence
    >
    class LBMSolver{
        public:
            template <grid::BoundaryResolver<VS, L> BR, grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
            explicit LBMSolver(
                grid::Grid<VS, L>& grid,
                EqPolicy eq_policy,
                CollOp collisional_operator,
                Force forcing_scheme,
                BCs bcs,
                Convergence convergence,
                BR boundary_resolver,
                const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state
            ) noexcept :
                grid_{grid},
                collision_step_{
                    std::move(eq_policy),
                    std::move(collisional_operator),
                    std::move(forcing_scheme),
                    grid_.populations(),
                    grid_.macroState()
                },
                bcs_{std::move(bcs)},
                convergence_{std::move(convergence)},
                fluid_nodes_{grid::computeFluidNodes<VS::D>(grid_.layout(), bcs_.solidNodes())},
                streaming_links_{grid::computeStreamingLinks<VS>(grid_.layout(), fluid_nodes_, boundary_resolver)} {
                    initializePopulations(initial_macro_state);
                    initializeMacroState(initial_macro_state);
                } 
            

            void solve(IterIndex max_it) {
                for(IterIndex it = 1; it <= max_it; ++it) {
                    grid_.macroState().swapVelocityBuffers();
                    collisionStep();
                    grid_.populations().swapBuffers();
                    streamingStep();
                    bcs_.applyBoundaryConditions();
                    grid_.populations().swapBuffers();
                    if(convergence_.checkConvergence(it)) {
                        tbx::io::print("Converged reached at iteration: ", it);
                        break;
                    }
                }
            }

        private:
            grid::Grid<VS, L>& grid_;
            collision::CollisionStep<VS, EqPolicy, CollOp, Force>  collision_step_;
            BCs         bcs_;
            Convergence convergence_;

            const GridBuffer<Index>               fluid_nodes_;
            const GridBuffer<grid::StreamingLink> streaming_links_;

            void collisionStep() {
                for(Index idx : fluid_nodes_)
                    collision_step_.collide(idx);
            }

            void streamingStep() {
                for (const grid::StreamingLink& link : streaming_links_)
                    grid_.populations().f_new(link.target.idx, link.target.q) = grid_.populations().f(link.source.idx, link.source.q); 
            }

            

            template <grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
            void initializePopulations(const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state) noexcept {
                for (Index idx = 0; idx < grid_.layout().gridVolume(); ++idx) {
                    const Coords<VS::D> coords      = grid_.layout().idxToCoords(idx);
                    const Populations<VS::Q> f_eq_0 = collision_step_.computeInitialEquilibriumDistribution(
                        initial_macro_state.rho0(coords),
                        initial_macro_state.u0(coords)
                    );
                    grid_.populations().initialize(idx, f_eq_0);
                }    
            }

            template <grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
            void initializeMacroState(const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state) noexcept {
                for (Index idx : fluid_nodes_) {
                    const Coords<VS::D> coords = grid_.layout().idxToCoords(idx);
                    grid_.macroState().initialize(
                        idx,
                        initial_macro_state.rho0(coords),
                        initial_macro_state.u0(coords)
                    );
                }     
            }

    };
} // namespace lbm::solver

