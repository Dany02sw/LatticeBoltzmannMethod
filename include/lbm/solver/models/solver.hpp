#pragma once

#include <lbm/types.hpp>
#include <lbm/solver/concepts.hpp>
#include <lbm/velocity/utils.hpp>
#include <lbm/linalg/operators/elementwise.hpp>
#include <lbm/convergence/convergence.hpp>
#include <toolbox/io/print.hpp>

namespace lbm::solver {
    template <typename VS, typename G, typename CM, typename BCs>
        requires CoherentGridAndVelocitySet<G, VS> && DimensionAndBoundaryConditions<BCs, VS::D>
    class LBMSolver{

        public:
            explicit LBMSolver(G g, CM cm, BCs bcs_) noexcept :
                grid{std::move(g)},
                collision{std::move(cm)},
                bcs{std::move(bcs_)}
                {} 

            void solve(TimeIndex timesteps){
                for(TimeIndex t = 0; t < timesteps; ++t){
                    utils::print("Time: ", t);
                    collisionStep();
                    streamingStep();
                    bcs.apply(grid);
                    grid.swapBuffers();
                }
            }

            template <convergence::ConvergenceCriterion<G> CC>
            void solve(TimeIndex timesteps){
                for(TimeIndex t = 0; t < timesteps; ++t){
                    toolbox::io::print("Time: ", t);
                    collisionStep();
                    streamingStep();
                    bcs.apply(grid);
                    grid.swapBuffers();
                }
            }

        private:
            G   grid;
            CM  collision;
            BCs bcs;

            void collisionStep(){
                for(Index idx : grid.fluidNodes())
                    collision.collide(grid, idx);
            }

            void streamingStep() {
                using linalg::operator+;
                for(Index idx : grid.fluidNodes())
                    for(PopIndex q = 0; q < VS::Q; ++q)
                        grid.f_new(computeTargetFlatIndex(idx, q), q) = grid.f(idx, q);
            }

            [[nodiscard]] Index computeTargetFlatIndex(Index idx, PopIndex q) const noexcept {
                const Direction<VS::D> c_q            = velocity::velocityVector<VS>(q);
                const Coords<VS::D>    current_coords = grid.idxToCoords(idx);
                const Coords<VS::D>    new_coords     = current_coords + c_q;
                return grid.nodeIndex(new_coords);
            }

    };
} // namespace lbm::solver

