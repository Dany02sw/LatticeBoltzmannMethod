#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/linalg/detail/peculiar_component.hpp>

namespace lbm::velocity {

    template <VelocitySet VS, PopIndex Qq, Dim... Ds>
    [[nodiscard]] constexpr Field<VS::D> peculiarImpl(const Field<VS::D>& u, std::index_sequence<Ds...>) noexcept {
        return Field<VS::D>{ detail::peculiarComponent<VS, Qq, Ds>(u[Ds])... };
    }

    template <VelocitySet VS, PopIndex Qq>
    [[nodiscard]] constexpr Field<VS::D> peculiar(const Field<VS::D>& u) noexcept {
        return peculiarImpl<VS, Qq>(u, std::make_index_sequence<VS::D>{});
    }

} // namespace lbm::velocity