#pragma once 

#include <array>
#include <lbm/types.hpp>

namespace lbm::velocity::detail {

    template <LatticeSize Q>
    [[nodiscard]] consteval bool checkWeightsBounds(const std::array<Real, Q>& weights) {
        for(Real w_q : weights)
            if(w_q < 0.0 || w_q > Real(1))
                return false;
        
        return true;
    }


    template <LatticeSize Q>
    [[nodiscard]] consteval bool checkWeightsSum(const std::array<Real, Q>& weights) {
        constexpr Real tol = 1e-12;
        Real sum{};

        for(Real w_q : weights)
            sum += w_q;

        return ( (sum > Real(1) - tol) && (sum < Real(1) + tol) );
    }

} // namespace lbm::velocity::detail