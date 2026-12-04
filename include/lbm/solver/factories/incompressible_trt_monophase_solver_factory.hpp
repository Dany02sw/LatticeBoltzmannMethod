#pragma once

#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/incompressible.hpp>
#include <lbm/collision/operators/trt.hpp>
#include <lbm/solver/factories/detail/monophase_solver_factory.hpp>

namespace lbm::solver {

    template <velocity::VelocitySet VS, collision::MagicNumber MN = collision::MagicNumber::StraightWall>
    using IncompressibleTrtMonophaseSolverFactory =
        detail::MonophaseSolverFactory<VS, equilibrium::Incompressible<VS>, collision::TRT<VS>>;

} // namespace lbm::solver