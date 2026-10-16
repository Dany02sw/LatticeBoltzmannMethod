#pragma once

#include <lbm/types.hpp>

namespace lbm::bcs {

    template <Dim D, typename... Policies>
    struct DomainBC{
        using policies_tuple = std::tuple<Policies...>;
        policies_tuple policies;
    };

} // namespace lbm::bcs
