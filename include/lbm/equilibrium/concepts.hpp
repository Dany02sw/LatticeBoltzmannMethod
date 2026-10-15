#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/equilibrium/detail/equilibrium_input.hpp>

namespace lbm::equilibrium {

    template <typename P>
    concept EquilibriumPolicy = requires(const P& p, detail::NodalInput nodal, detail::PopulationInput population) {
        { p(nodal, population) } -> std::same_as<Real>;
    };

} // namespace lbm::equilibrium