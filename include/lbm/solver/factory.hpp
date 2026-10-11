#pragma once

#include <lbm/solver/concepts.hpp>
#include <lbm/solver/models/solver.hpp>

namespace lbm::solver {
    
    template <typename VS, typename G, typename CM, typename BCs>
        requires CoherentGridAndVelocitySet<G, VS>
    auto makeSolver(G g, CM cm, BCs bcs){
        return LBMSolver<VS,G,CM,BCs>(std::move(g), std::move(cm), std::move(bcs));
    }

} // namespace lbm::solver

