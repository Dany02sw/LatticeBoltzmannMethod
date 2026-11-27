#pragma once

#include <string_view>
#include <cmath>

#include <tbx/linalg/operators/binary/max_op.hpp>

#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits_fwd.hpp>
#include <lbm/postprocess/norm/traits/detail/l2_base.hpp>


namespace lbm::postprocess {

    template <>
    struct NormTraits<NormKind::LInf> : detail::L2Base {
        using GridReductionOp = tbx::linalg::MaxOp;
        static constexpr std::string_view name = "LInf";

        [[nodiscard]] static Real finalize(Real x, Real) noexcept { return std::sqrt(x); }
    };

} // namespace lbm::postprocess