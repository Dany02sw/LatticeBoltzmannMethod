#pragma once

#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/incompressible.hpp>
#include <lbm/collision/operators/srt.hpp>
#include <lbm/solver/factories/detail/monophase_solver_factory.hpp>

namespace lbm::solver {

    template <velocity::VelocitySet VS>
    using IncompressibleSrtMonophaseSolverFactory =
        detail::MonophaseSolverFactory<VS, equilibrium::Incompressible<VS>, collision::SRT<VS>>;

} // namespace lbm::solver