#pragma once

#include <string_view>
#include <cmath>

#include <tbx/linalg/operators/binary/sum_op.hpp>

#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits_fwd.hpp>
#include <lbm/postprocess/norm/traits/detail/l2_base.hpp>


namespace lbm::postprocess {

    template <>
    struct NormTraits<NormKind::L2> : detail::L2Base {
        using GridReductionOp = tbx::linalg::SumOp;
        static constexpr std::string_view name = "L2";

        [[nodiscard]] static Real finalize(Real x, Real cm) noexcept { return std::sqrt(cm * x); }
    };

} // namespace lbm::postprocess