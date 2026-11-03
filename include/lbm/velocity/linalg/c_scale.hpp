#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/linalg/detail/scaled_component.hpp>

namespace lbm::velocity {

    template <VelocitySet VS, PopIndex Qq, Dim... Ds>
    [[nodiscard]] constexpr Field<VS::D> cScaleImpl(Real scalar, std::index_sequence<Ds...>) noexcept {
        return Field<VS::D>{ detail::scaledComponent<VS, Qq, Ds>(scalar)... };
    }

    template <VelocitySet VS, PopIndex Qq>
    [[nodiscard]] constexpr Field<VS::D> cScale(Real scalar) noexcept {
        return cScaleImpl<VS, Qq>(scalar, std::make_index_sequence<VS::D>{});
    }

} // namespace lbm::velocity