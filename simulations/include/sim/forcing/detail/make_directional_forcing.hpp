#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>


namespace sim::forcing::detail {

    template<lbm::velocity::VelocitySet VS, std::size_t FlowAxis, typename ForcingFactory>
    [[nodiscard]] auto makeDirectionalForcing(ForcingFactory&& make_forcing_scheme, lbm::Real magnitude) noexcept {
        lbm::Field<VS::D> f{};
        f[FlowAxis] = magnitude;
        auto forcing_scheme = std::forward<ForcingFactory>(make_forcing_scheme)([=] (lbm::Index) noexcept { return f; });
        static_assert(lbm::forcing::ActiveForcingScheme<decltype(forcing_scheme), VS>, "ForcingFactory must produce an ActiveForcingScheme!");
        return forcing_scheme;
    }

} // namespace sim::forcing::detail