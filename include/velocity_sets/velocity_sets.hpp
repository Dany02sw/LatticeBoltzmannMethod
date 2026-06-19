#pragma once

#include <array>
#include <concepts>

#include "d1q3.hpp"
#include "d2q9.hpp"
#include "d3q19.hpp"

namespace lbm::velocity{

// Enum class for velocity sets _______________________________________________________________________________
enum class Type{
    D1Q3,
    D2Q9,
    D3Q19
};

// Traits ______________________________________________________________________________________________________
// For now we only have one setof velocities per dimension,
// therefore we set the traits only using template parameter D.
// We need to introduce also parameter Q in case of an extension.

/// @brief Traits for selecting the velocty type
/// @tparam VT velocity set type
template <Type VT>
struct Traits;

/// @brief Specialization of the trait for D1Q3
template <>
struct Traits<Type::D1Q3>{ using type = D1Q3; };

/// @brief Specialization of the trait for D2Q9
template <>
struct Traits<Type::D2Q9>{ using type = D2Q9; };

/// @brief Specialization of the trait for D3Q19
template <>
struct Traits<Type::D3Q19>{ using type = D3Q19; };


// Concepts to validate an extra user defined velocity set __________________________________________________________________________
// --- Base concept ---
template <typename VS>
concept VelocitySet = 
    std::same_as<std::remove_cvref_t<decltype(VS::D)>,          int> && // check if D is an int
    std::same_as<std::remove_cvref_t<decltype(VS::Q)>,          int> && // check if Q is an int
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


} /*lbm::velocity*/



