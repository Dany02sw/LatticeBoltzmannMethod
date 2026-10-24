#pragma once

#include <string_view>
#include <cmath>

#include <lbm/grid/norm/norm_kind.hpp>
#include <lbm/grid/norm/traits/norm_traits_fwd.hpp>
#include <lbm/grid/norm/traits/detail/l2_base.hpp>
#include <lbm/linalg/operators/binary/max_op.hpp>


namespace lbm::grid {

    template <>
    struct NormTraits<NormKind::LInf> : detail::L2Base {
        using GridReductionOp = linalg::MaxOp;
        static constexpr std::string_view name = "LInf";

        [[nodiscard]] static Real finalize(Real x, Real) noexcept { return std::sqrt(x); }
    };

} // namespace lbm::grid