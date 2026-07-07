#pragma once

#include "validation.hpp"

#include <solver/detail/solver.hpp>

namespace lbm::solver {

    /*
    WE CAN MOVE HERE THE DOMAIN PARAMETERS SO THAT THE FACTORY CAN SPLIT THE DOMAIN IN MPI  
    */
    
    template <typename VS, typename G, typename CM, typename BCs>
        requires CoherentGridAndVelocitySet<G, VS>
    auto makeSolver(G g, CM cm, BCs bcs){
        return LBMSolver<VS,G,CM,BCs>(std::move(g), std::move(cm), std::move(bcs));
    }

} /* lbm::solver */

