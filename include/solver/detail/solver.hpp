#pragma once

#include "../validation.hpp"

namespace lbm::solver {

    using namespace lbm;
    
    template <typename G, typename VS, typename BCs>
        requires CoherentGridAndVelocitySet<G, VS>
    class LBMSolver{
        private:
            G grid;
            BCs bcs;
            std::vector<double> f_eq;
            const double omega;
            const double dt;

        public:
            explicit LBMSolver(G g, BCs bcs_, double omega_) :
                grid{std::move(grid)},
                bcs{std::move(bcs_)},
                f_eq(g.size(), 0.0), // TO BE IMPLEMENTED INSIDE THE GRIDS
                omega{omega_} { // TODO: dt MISSING
                    // TODO: STATIC ASSERT TO CHECK COHERENCE BETWEEN DIMENSIONALITY AND NUMBER OF BCS FOR THE MOMENT
                } 

    };
} /* lbm::solver */

