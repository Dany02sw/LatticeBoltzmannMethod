#pragma once

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>

#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/detail/compute_fluid_nodes.hpp>

#include <lbm/equilibrium/concepts.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/solver/detail/collision_step.hpp>

#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/domain_bcs.hpp>

#include <lbm/convergence/concepts.hpp>
#include <lbm/convergence/convergence_group.hpp>

#include <lbm/linalg/operators/elementwise/sum.hpp>


namespace lbm::solver {
    template <
        velocity::VelocitySet VS,
        grid::Layout<VS::D>   L,
        equilibrium::EquilibriumPolicy EqPolicy,
        collision::CollisionalOperator<VS> CollOp,
        force::ForcingScheme<VS> Force,
        bcs::BoundaryConditionSet BCs,
        convergence::CheckableCriterion Convergence
    >
    class LBMSolver{
        public:
            explicit LBMSolver(
                grid::Grid<VS, L>& grid,
                EqPolicy eq_policy,
                CollOp collisional_operator,
                Force forcing_scheme,
                BCs bcs,
                Convergence convergence,
                Real rho_0,
                const Field<VS::D>& u_0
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
                fluid_nodes_{grid::detail::computeFluidNodes<VS::D>(grid_.layout())} {
                    initializePopulations(rho_0, u_0);
                    initializeMacroState(rho_0, u_0);
                } 
            

            void solve(IterIndex max_it) {
                for(IterIndex it = 0; it < max_it; ++it) {
                    tbx::io::print("Iteration: ", it);
                    collisionStep();
                    streamingStep();
                    bcs_.applyBoundaryConditions();
                    grid_.populations().swapBuffers();
                    if(convergence_.checkConvergence(it)) {
                        tbx::io::print("Converged reached at iteration: ", it);
                        break;
                    }
                    grid_.macroState().swapVelocityBuffers();
                }
            }

        private:
            grid::Grid<VS, L>& grid_;
            collision::CollisionStep<VS, EqPolicy, CollOp, Force>  collision_step_;
            BCs bcs_;
            Convergence convergence_;
            const GridBuffer<Index> fluid_nodes_;

            void collisionStep() {
                for(Index idx : fluid_nodes_)
                    collision_step_.collide(idx);
            }

            void streamingStep() {
                for(Index idx : fluid_nodes_)
                    for(PopIndex q = 0; q < VS::Q; ++q) {
                        const Index target_idx = computeTargetFlatIndex(idx, q);
                        grid_.populations().f_new(target_idx, q) = grid_.populations().f(idx, q);
                    }
            }

            [[nodiscard]] Index computeTargetFlatIndex(Index idx, PopIndex q) const noexcept {
                using linalg::operator+;
                const Direction<VS::D> c_q            = VS::directions[q];
                const Coords<VS::D>    current_coords = grid_.layout().idxToCoords(idx);
                const Coords<VS::D>    new_coords     = current_coords + c_q;
                return grid_.layout().nodeIndex(new_coords);
            }


            void initializePopulations(Real rho_0, const Field<VS::D>& u_0) noexcept {
                const Populations<VS::Q> f_eq_0 = collision_step_.computeInitialEquilibriumDistribution(rho_0, u_0);
                for (Index idx = 0; idx < grid_.layout().gridVolume(); ++idx)
                    grid_.populations().initialize(idx, f_eq_0);
            }

            void initializeMacroState(Real rho_0, const Field<VS::D>& u_0) noexcept {
                for (Index idx : fluid_nodes_)
                    grid_.macroState().initialize(idx, rho_0, u_0);
            }

    };
} // namespace lbm::solver

