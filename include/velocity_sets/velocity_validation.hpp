#pragma once

#include <array>
#include <concepts>
#include <utility>

namespace lbm::velocity {
    
    // Concepts to validate an extra user defined velocity set __________________________________________________________________________
    // --- Base concept ---
    template <typename VS>
    concept VelocitySet = 
        std::same_as<std::remove_cvref_t<decltype(VS::D)>,          int> && // check if D is an int
        std::same_as<std::remove_cvref_t<decltype(VS::Q)>,          int> && // check if Q is an int
        std::same_as<std::remove_cvref_t<decltype(VS::CS2)>,     double> &&
        std::same_as<typename decltype(VS::weights)::value_type, double>;   // check if weights is an array of doubles(typename because array is a template parameter dependent object)

    // --- Concept for 1D velocities --- 
    template <typename VS>
    concept VelocitySet1D = 
        VelocitySet<VS> && 
        std::same_as<typename decltype(VS::cx)::value_type,         int>;   // check if cx is an array of int

    // --- Concept for 2D velocities ---
    template <typename VS>
    concept VelocitySet2D = 
        VelocitySet1D<VS> &&
        std::same_as<typename decltype(VS::cy)::value_type,         int>;   // check if cy is an array of int

    // --- Concept for 3D velocities ---
    template <typename VS>
    concept VelocitySet3D = 
        VelocitySet2D<VS> &&
        std::same_as<typename decltype(VS::cz)::value_type,         int>;   // check if cz is an array of int

    // Subnamespace for checking the opposite velocities ___________________________________________________________________________
    namespace detail {
        
        // --- Opposite validation in dimension 1 ---
        template <int Q>
        constexpr bool checkOpposite1D(const std::array<int, Q>& cx, const std::array<int, Q>& opp){
            for(int q = 1; q < Q; ++q)
                if(cx[opp[q]] != -cx[q])
                    return false;
            return true;
        }

        // --- Opposite validation in dimension 2 ---
        template <int Q>
        constexpr bool checkOpposite2D(
            const std::array<int, Q>& cx, const std::array<int, Q>& cy,
            const std::array<int, Q>& opp){
            for(int q = 1; q < Q; ++q)
                if(cx[opp[q]] != -cx[q] || cy[opp[q]] != -cy[q])
                    return false;
            return true;
        }

        // --- Opposite validation in dimension 3 ---
        template <int Q>
        constexpr bool checkOpposite3D(
            const std::array<int, Q>& cx, const std::array<int, Q>& cy, const std::array<int, Q>& cz,
            const std::array<int, Q>& opp){
            for(int q = 1; q < Q; ++q)
                if(cx[opp[q]] != -cx[q] || cy[opp[q]] != -cy[q] || cz[opp[q]] != -cz[q])
                    return false;
            return true;
        }


    } /* detail */

} /* lbm::velocity */