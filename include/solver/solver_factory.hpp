#pragma once

#include "validation.hpp"
#include "./detail/solver.hpp"

namespace lbm::solver {

    /*
    WE CAN MOVE HERE THE DOMAIN PARAMETERS SO THAT THE FACTORY CAN SPLIT THE DOMAIN IN MPI  
    */
    
    template <typename G, typename VS, typename BCs>
        requires CoherentGridAndVelocitySet<G, VS>
    auto makeSolver(G g, BCs bcs, double omega){
        return LBMSolver<G,VS,BCs>(std::move(g), std::move(bcs), omega);
    }

} /* lbm::solver */

