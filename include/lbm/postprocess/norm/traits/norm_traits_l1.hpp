#pragma once

#include <string_view>

#include <lbm/types.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits_fwd.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>
#include <lbm/linalg/operators/binary/sum_op.hpp>
#include <lbm/linalg/operators/norm/norm_l1.hpp>


namespace lbm::postprocess {

    template <>
    struct NormTraits<NormKind::L1> {
        using GridReductionOp = linalg::SumOp;

        static constexpr std::string_view name = "L1";

        template <Dim D>
        [[nodiscard]] static constexpr Real nodalContribution(const Field<D>& a) noexcept {
            return linalg::normL1(a);
        }

        template <Dim D>
        [[nodiscard]] static constexpr Real nodalContribution(const Field<D>& a, const Field<D>& b) noexcept {
            using linalg::operator-;
            return linalg::normL1(a - b);
        }

        [[nodiscard]] static Real finalize(Real x, Real cm) noexcept { return cm * x; }
    };

} // namespace lbm::postprocess