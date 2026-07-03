#pragma once

#include "../validation.hpp"

namespace lbm::solver {

    using namespace lbm;
    
    template <typename G, typename VS, typename BCs>
        requires 
            CoherentGridAndVelocitySet<G, VS> &&
            DimensionAndBoundaryConditions<BCs, VS::D>
    class LBMSolver{
        private:
            G grid;
            BCs bcs;
            std::vector<double> f_eq;
            const double omega;

        public:
            explicit LBMSolver(G g, BCs bcs_, double omega_) :
                grid{std::move(g)},
                bcs{std::move(bcs_)},
                f_eq(grid.size(), 0.0),
                omega{omega_} {} 

    };
} /* lbm::solver */

