#pragma once

#include <velocity/velocity.hpp>
#include <equilibrium/validation.hpp>
#include <equilibrium/models/bgk.hpp>
#include <equilibrium/models/incompressible.hpp>

namespace lbm::equilibrium::detail {

    using VS1 = velocity::D1Q3;
    using VS2 = velocity::D2Q9;
    using VS3 = velocity::D3Q19;

    static_assert(EquilibriumModel<BGKEquilibrium<VS1>, VS1>);
    static_assert(EquilibriumModel<IncompressibleEquilibrium<VS1>, VS1>);

    static_assert(EquilibriumModel<BGKEquilibrium<VS2>, VS2>);
    static_assert(EquilibriumModel<IncompressibleEquilibrium<VS2>, VS2>);

    static_assert(EquilibriumModel<BGKEquilibrium<VS3>, VS3>);
    static_assert(EquilibriumModel<IncompressibleEquilibrium<VS3>, VS3>);

} // namespace lbm::equilibrium