#pragma once

#include <type_traits>

#include "../../velocity_sets/velocity_validation.hpp"

namespace lbm::equilibrium {
    
    using namespace lbm;

    /// @brief Build a std::array with the components of the velocity index q, with dimension dispatch
    /// @tparam VS : velocity set
    /// @param q : velocity index
    /// @return std::array<int, Dimension>  
    template <velocity::VelocitySet VS>
    constexpr std::array<int, VS::D> velocityVector(int q){
        if constexpr(VS::D == 1) return { VS::cx[q] };
        if constexpr(VS::D == 2) return { VS::cx[q], VS::cy[q] };
        if constexpr(VS::D == 3) return { VS::cx[q], VS::cy[q], VS::cz[q] };
    }


    template<int N, typename A, typename B>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr double dot(const std::array<A,N>& a, const std::array<B,N>& b){
        double result = 0.0;
        for(int i = 0; i < N; ++i)
            result += a[i]*b[i];

        return result;
    }

    template <int N, typename T>
    constexpr std::array<T, N> addArray(const std::array<T, N>& a, const std::array<T, N>& b){
        std::array<T, N> result;
        for(int i = 0; i < N; ++i)
            result[i] = a[i] + b[i];
            
        return result;
    }

} /* lbm::equilibrium */