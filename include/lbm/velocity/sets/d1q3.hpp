#pragma once

#include <lbm/types.hpp>
#include <lbm/constants/constants.hpp>
#include <lbm/velocity/detail/check.hpp>

namespace lbm::velocity{

    namespace detail {
    
        /**
         * Literal weights for D1Q3
         */
        struct D1Q3Weights {
            static constexpr Real rest      = Real(2)/3;
            static constexpr Real cartesian = Real(1)/6;
        };
    
    } // namespace detail

    /**
     * D1Q3 velocity set — 1D, 3 directions.
     * 
     * Index layout:
     * 2 0 1
     *
     */
    struct D1Q3 {

        using W = detail::D1Q3Weights;

        static constexpr Dim         D   = 1;
        static constexpr LatticeSize Q   = 3;
        static constexpr Real        CS2 = constants::cs2;
        
        static constexpr WeightsSet<Q> weights = {
            W::rest,
            W::cartesian, W::cartesian
        };
        static constexpr DirectionSet<D, Q> directions = { {{0}, {1}, {-1}} };
        static constexpr OppIndices<Q>      opp        = { 0, 2, 1 };

        static_assert(detail::checkOpposite<D, Q>(directions, opp), "Error: opposite velocities do not match!");
        static_assert(detail::checkWeightsBounds<Q>(weights),       "Error: weights out of bounds!");
        static_assert(detail::checkWeightsSum<Q>(weights),          "Error: weights do not sum to 1.0!");
    };

} // namespace lbm::velocity
