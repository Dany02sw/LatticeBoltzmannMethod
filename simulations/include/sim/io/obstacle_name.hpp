#pragma once

#include <string_view>
#include <string>

#include <lbm/types.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>

#include <sim/io/detail/throw_invalid.hpp>

namespace sim::io {

    template <lbm::Dim D>
    [[nodiscard]] constexpr std::string_view toStringView(lbm::postprocess::NormKind nk) {
        if constexpr (D == 2) {
            switch (nk) {
                case lbm::postprocess::NormKind::L2:   return "circle";
                case lbm::postprocess::NormKind::LInf: return "square";
                case lbm::postprocess::NormKind::L1:   return "diamond";
            }
        } else if constexpr (D == 3) {
            switch (nk) {
                case lbm::postprocess::NormKind::L2:   return "sphere";
                case lbm::postprocess::NormKind::LInf: return "cube";
                case lbm::postprocess::NormKind::L1:   return "octahedron";
            }
        } else {
            static_assert(D == 2 || D == 3, "obstacleName: only defined for D = 2 or D = 3");
        }
        detail::throwInvalid("Norm Kind");
    }

    template <lbm::Dim D>
    [[nodiscard]] std::string obstacleName(lbm::postprocess::NormKind nk) {
        return std::string(toStringView<D>(nk));
    }

} // namespace sim::io