#pragma once

#include <string_view>

#include <tbx/linalg/operators/elementwise/subtraction.hpp>
#include <tbx/linalg/operators/binary/sum_op.hpp>
#include <tbx/linalg/operators/norm/norm_l1.hpp>

#include <lbm/types.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits_fwd.hpp>


namespace lbm::postprocess {

    template <>
    struct NormTraits<NormKind::L1> {
        using GridReductionOp = tbx::linalg::SumOp;

        static constexpr std::string_view name = "L1";

        template <typename V>
        [[nodiscard]] static constexpr Real nodalContribution(const V& a) noexcept {
            return tbx::linalg::normL1(a);
        }

        template <typename V>
        [[nodiscard]] static constexpr Real nodalContribution(const V& a, const V& b) noexcept {
            using tbx::linalg::operator-;
            return tbx::linalg::normL1(a - b);
        }

        [[nodiscard]] static Real finalize(Real x, Real cm) noexcept { return cm * x; }
    };

} // namespace lbm::postprocess