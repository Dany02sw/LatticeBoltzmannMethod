#pragma once

#include <solver/validation.hpp>
#include <velocity/utils.hpp>
#include <linalg/operators/elementwise.hpp>
#include <utils/print.hpp>

namespace lbm::solver {
    template <typename VS, typename G, typename CM, typename BCs>
        requires CoherentGridAndVelocitySet<G, VS> &&
                 DimensionAndBoundaryConditions<BCs, VS::D>
    class LBMSolver{
        private:
            G grid;
            CM collision;
            BCs bcs;

            void collisionStep(){
                for(int idx : grid.fluidNodes())
                    collision.collide(grid, idx);
            }

            void streamingStep(){
                using lbm::linalg::operator+;

                for(int idx : grid.fluidNodes())
                    for(int q = 0; q < VS::Q; ++q){
                        const auto c_q            = velocity::velocityVector<VS>(q);
                        const auto current_coords = grid.idxToCoords(idx);
                        const auto new_coords     = current_coords + c_q;
                        const int  new_idx        = grid.nodeIndex(new_coords);
                        grid.f_new(new_idx, q)    = grid.f(idx, q);
                    }
            }

        public:
            explicit LBMSolver(G g, CM cm, BCs bcs_) :
                grid{std::move(g)},
                collision{std::move(cm)},
                bcs{std::move(bcs_)}{} 

            void solve(int timesteps){
                for(int t = 0; t < timesteps; ++t){
                    utils::print("Time: ", t);
                    collisionStep();
                    streamingStep();
                    bcs.apply(grid);
                    grid.swapBuffers();
                }
            }

    };
} // namespace lbm::solver

