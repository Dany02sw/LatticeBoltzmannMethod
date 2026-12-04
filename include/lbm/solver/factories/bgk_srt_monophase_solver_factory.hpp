#pragma once

#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/bgk.hpp>
#include <lbm/collision/operators/srt.hpp>
#include <lbm/solver/factories/detail/monophase_solver_factory.hpp>

namespace lbm::solver {

    template <velocity::VelocitySet VS>
    using BgkSrtMonophaseSolverFactory =
        detail::MonophaseSolverFactory<VS, equilibrium::BGK<VS>, collision::SRT<VS>>;

} // namespace lbm::solver