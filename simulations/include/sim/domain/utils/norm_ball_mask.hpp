#pragma once

#include <tbx/linalg/operators/norm/norm_l1.hpp>
#include <tbx/linalg/operators/norm/norm_l2_squared.hpp>
#include <tbx/linalg/operators/norm/norm_linf.hpp>
#include <tbx/linalg/operators/elementwise/subtraction.hpp>

#include <lbm/types.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>

#include <sim/domain/utils/detail/not_excluded_axis.hpp>

namespace sim::domain::utils {

    namespace detail {
    
        template <lbm::postprocess::NormKind NK> struct NormBallTraits;

        template <> struct NormBallTraits<lbm::postprocess::NormKind::L1> {
            template <typename T>
            [[nodiscard]] static constexpr auto apply(const T& t) noexcept {
                return tbx::linalg::normL1(t);
            }
        };
        template <> struct NormBallTraits<lbm::postprocess::NormKind::L2> {
            template <typename T>
            [[nodiscard]] static constexpr auto apply(const T& t) noexcept {
                return tbx::linalg::normL2Squared(t);
            }
        };
        template <> struct NormBallTraits<lbm::postprocess::NormKind::LInf> {
            template <typename T>
            [[nodiscard]] static constexpr auto apply(const T& t) noexcept {
                return tbx::linalg::normLInf(t);
            }
        };
    
    } // namespace detail


    template <lbm::Dim D, lbm::postprocess::NormKind NK, lbm::DimIndex ExcludedAxis = detail::kNotExcludedAxis>
        requires (D >= 2)
    struct NormBall {
        lbm::Coords<D> center;
        lbm::Coord     radius;

        [[nodiscard]] constexpr bool operator()(const lbm::Coords<D>& c) const noexcept {
            using tbx::linalg::operator-;
            lbm::Coords<D> diff = c - center;
            if constexpr (ExcludedAxis >= 0) {
                static_assert(ExcludedAxis < D, "ExcludedAxis cannot exceed physical dimension");
                diff[ExcludedAxis] = 0;
            }
            using Traits = detail::NormBallTraits<NK>;
            return Traits::apply(diff) <= Traits::apply(radius);
        }
    };

} // namespace sim::domain::utils