#pragma once

#include <concepts>
#include <utility>

#include "cartesian_grid.hpp"
#include "block_grid.hpp"
#include  "../velocity_sets/velocity_sets.hpp"

namespace lbm::grid {
    
// Enum class for Grid Types ____________________________________________________________________
enum class Type{
    CARTESIAN,
    BLOCK
};


// Grid traits definitions _______________________________________________________________________

/// @brief Traits to determine the correct grid to create
/// @tparam GT template parameter for grit type
template <Type GT, int D, int Q>
struct Traits;

template<int D, int Q>
struct Traits<Type::CARTESIAN, D, Q>{ using type = CartesianGrid<D, Q>; };

template<int D, int Q>
struct Traits<Type::BLOCK, D, Q>{ using type = BlockGrid<D, Q>; };


// Concepts _____________________________________________________________________________________
template <typename G>
concept Grid1D = requires(G& g, int x, int q){
    { g.f(x, q) }                -> std::same_as<double&>;
    { std::as_const(g).f(x, q) } -> std::same_as<double>;
    G::velocities;
};

template <typename G>
concept Grid2D = requires(G& g, int x, int y, int q){
    { g.f(x, y, q) }                -> std::same_as<double&>;
    { std::as_const(g).f(x, y, q) } -> std::same_as<double>;
    G::velocities;
};

template <typename G>
concept Grid3D = requires(G& g, int x, int y, int z, int q){
    { g.f(x, y, z, q) }                -> std::same_as<double&>;
    { std::as_const(g).f(x, y, z, q) } -> std::same_as<double>;
    G::velocities;
    g.nz();
};

} /* lbm::grid */
