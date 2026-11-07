#pragma once

#include <string_view>
#include <cmath>

#include <lbm/grid/postprocess/norm_kind.hpp>
#include <lbm/grid/postprocess/norm_traits/norm_traits_fwd.hpp>
#include <lbm/grid/postprocess/norm_traits/detail/l2_base.hpp>
#include <lbm/linalg/operators/binary/sum_op.hpp>


namespace lbm::grid {

    template <>
    struct NormTraits<NormKind::L2> : detail::L2Base {
        using GridReductionOp = linalg::SumOp;
        static constexpr std::string_view name = "L2";

        [[nodiscard]] static Real finalize(Real x, Real w) noexcept { return std::sqrt(w * x); }
    };

} // namespace lbm::grid