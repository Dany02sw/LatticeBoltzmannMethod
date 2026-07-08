#pragma once

#include <solver/validation.hpp>
#include <equilibrium/detail/utils.hpp>

namespace lbm::solver {

    using namespace lbm;
    
    template <typename VS, typename G, typename CM, typename BCs>
        requires 
            CoherentGridAndVelocitySet<G, VS> &&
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

            void streamingStep(){ // can be simplified if we compute how c_q influences the flat index
                for(int idx : grid.fluidNodes())
                    for(int q = 0; q < VS::Q; ++q){
                        const auto c_q            = equilibrium::velocityVector<VS::D>(q);
                        const auto current_coords = grid.idxToCoords(idx);
                        const auto new_coords     = equilibrium::addArray(current_coords, c_q);
                        grid.f_new(new_coords, q) = grid.f(idx, q);
                    }
            }

        public:
            explicit LBMSolver(G g, CM cm, BCs bcs_) :
                grid{std::move(g)},
                collision{std::move(cm)},
                bcs{std::move(bcs_)}{} 

            void solve(int timesteps){
                for(int t = 0; t < timesteps; ++t){
                    collisionStep();
                    streamingStep();
                    bcs.apply(grid);
                    grid.swapBuffer();
                }
            }

    };
} /* lbm::solver */

