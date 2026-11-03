#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/linalg/detail/accumulate_component.hpp>

namespace lbm::velocity {

    template <VelocitySet VS, PopIndex Qq, Dim... Ds>
    [[nodiscard]] constexpr Real cDotImpl(const Field<VS::D>& v, std::index_sequence<Ds...>) noexcept {
        Real cv{0};
        (detail::accumulateComponent<VS, Qq, Ds>(cv, v[Ds]), ...);
        return cv;
    }

    template <VelocitySet VS, PopIndex Qq>
    [[nodiscard]] constexpr Real cDot(const Field<VS::D>& v) noexcept {
        return cDotImpl<VS, Qq>(v, std::make_index_sequence<VS::D>{});
    }

} // namespace lbm::velocity