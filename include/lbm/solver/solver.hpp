#pragma once

#include <toolbox/io/print.hpp>

#include <lbm/types.hpp>

#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/layout/concepts.hpp>
#include <lbm/grid/grid.hpp>

#include <lbm/equilibrium/concepts.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/solver/detail/collision_step.hpp>

#include <lbm/linalg/operators/elementwise/sum.hpp>

namespace lbm::solver {
    template <
        velocity::VelocitySet VS,
        grid::Layout<VS::D>   L,
        equilibrium::EquilibriumPolicy EqPolicy,
        collision::CollisionalOperator<VS> CollOp,
        force::ForcingScheme<VS> Force,
        typename BCs
    >
    class LBMSolver{
        public:
            explicit LBMSolver(
                L layout,
                EqPolicy eq_policy,
                CollOp collisional_operator,
                Force forcing_scheme,
                BCs bcs
            ) noexcept :
                grid_{std::move(layout)},
                collision_step_{std::move(eq_policy), std::move(collisional_operator), std::move(forcing_scheme)},
                bcs_{std::move(bcs)}
                {} 

            void solve(TimeIndex timesteps){
                for(TimeIndex t = 0; t < timesteps; ++t){
                    toolbox::io::print("Time: ", t);
                    collisionStep();
                    streamingStep();
                    bcs_.apply(grid_);
                    grid_.swapBuffers();
                }
            }

        private:
            grid::Grid<VS, L> grid_;
            collision::CollisionStep<VS, EqPolicy, CollOp, Force>  collision_step_;
            BCs bcs_;

            void collisionStep() {
                for(Index idx : grid_.fluidNodes())
                    collision_step_.collide(grid_, idx);
            }

            void streamingStep() {
                for(Index idx : grid_.fluidNodes())
                    for(PopIndex q = 0; q < VS::Q; ++q)
                        grid_.f_new(computeTargetFlatIndex(idx, q), q) = grid_.f(idx, q);
            }

            [[nodiscard]] Index computeTargetFlatIndex(Index idx, PopIndex q) const noexcept {
                using linalg::operator+;
                const Direction<VS::D> c_q            = VS::directions[q];
                const Coords<VS::D>    current_coords = grid_.idxToCoords(idx);
                const Coords<VS::D>    new_coords     = current_coords + c_q;
                return grid_.nodeIndex(new_coords);
            }

    };
} // namespace lbm::solver

