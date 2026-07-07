#pragma once

#include <solver/validation.hpp>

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

            void streamingStep(){
                /* TODO:
                 * si può far in questo caso un loop su coordinate fisiche, prima
                 * si calcola la direzione corrispondente al nodo della griglia e alla velocotà
                 * e poi si scrive nel punto corrispondente, magari scrivendo una helper che aggiorna gli 
                 * indici sommando due array e che sia templatizzata;
                 */
            }

        public:
            explicit LBMSolver(G g, CM cm, BCs bcs_) :
                grid{std::move(g)},
                collision{std::move(cm)},
                bcs{std::move(bcs_)}{} 

            void solve(int timesteps){
                for(int t = 0; t < timesteps; ++t){
                    collisionStep(idx);
                    streamingStep(idx);
                    bcs.apply(grid);
                    grid.swapBuffer();
                }
            }

    };
} /* lbm::solver */

