#pragma once

#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/bgk.hpp>
#include <lbm/collision/operators/trt.hpp>
#include <lbm/solver/factories/detail/monophase_solver_factory.hpp>

namespace lbm::solver {

    template <velocity::VelocitySet VS, collision::MagicNumber MN = collision::MagicNumber::StraightWall>
    using BgkTrtMonophaseSolverFactory =
        detail::MonophaseSolverFactory<VS, equilibrium::BGK<VS>, collision::TRT<VS, MN>>;

} // namespace lbm::solver