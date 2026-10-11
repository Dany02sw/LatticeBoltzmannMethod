#pragma once 

#include <array>
#include <lbm/types.hpp>

namespace lbm::velocity::detail {

    template <LatticeSize Q>
    [[nodiscard]] constexpr bool checkWeightsBounds(const std::array<Real, Q>& weights) {
        for(Real w_q : weights)
            if(w_q < 0.0 || w_q > 1.0)
                return false;
        
        return true;
    }


    template <LatticeSize Q>
    [[nodiscard]] constexpr bool checkWeightsSum(const std::array<Real, Q>& weights) {
        constexpr Real tol = 1e-12;
        Real sum{};

        for(Real w_q : weights)
            sum += w_q;

        return ( (sum > Real(1) - tol) && (sum < Real(1) + tol) );
    }


    template <LatticeSize Q>
    [[nodiscard]] constexpr bool checkWeights(const std::array<Real, Q>& weights) {
        return checkWeightsBounds(weights) && checkWeightsSum(weights);
    }
   

} // namespace lbm::velocity::detail