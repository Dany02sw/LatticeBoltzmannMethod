#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::velocity {

    template <velocity::VelocitySet VS>
    struct HermiteConstants {
        inline static constexpr Real one      = Real(1);
        inline static constexpr Real one_half = one / Real(2);
        
        inline static constexpr Real one_over_cs2           = one / VS::CS2;
        inline static constexpr Real one_over_cs4           = one_over_cs2 * one_over_cs2;
        inline static constexpr Real one_over_two_times_cs2 = one_half * one_over_cs2;
        inline static constexpr Real one_over_two_times_cs4 = one_half * one_over_cs4;
    };

} // namespace lbm::velocity