#pragma once

#include <lbm/types.hpp>
#include <lbm/bcs/detail/concepts.hpp>


namespace lbm::bcs::detail {

    template <Dim D, HasDim... Ts>
    [[nodiscard]] consteval bool sameDim() noexcept {
        return (... && (Ts::D == D));
    }

} // namespace lbm::bcs::detail