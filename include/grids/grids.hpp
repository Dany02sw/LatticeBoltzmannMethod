#pragma once

#include <concepts>
#include <utility>

#include <detail/cartesian_grid.hpp>
#include <detail/block_grid.hpp>
#include <velocity_sets/velocity_sets.hpp>

namespace lbm::grid {
    
    enum class Type{
        CARTESIAN,
        BLOCK
    };


    template <Type GT, int D, int Q> struct Traits;
    template<int D, int Q> struct Traits<Type::CARTESIAN, D, Q> { using type = CartesianGrid<D, Q>; };
    template<int D, int Q> struct Traits<Type::BLOCK,     D, Q> { using type = BlockGrid<D, Q>; };


    template <typename G>
    concept Grid = requires(G& g){
        G::velocities;
        { g.swapBuffers() } -> std::same_as<void>;
        { g.size() }        -> std::same_as<int>;
    };

    template <typename G>
    concept Grid1D =
        Grid<G> &&
        requires(G& g, int x, std::array<int,1>& coords, int q){
            { g.f(x, q) }                -> std::same_as<double&>;
            { std::as_const(g).f(x, q) } -> std::same_as<double>;
            { g.f_new(coords, q) }       -> std::same_as<double&>;
            { g.nx() }                   -> std::same_as<int>;
        };

    template <typename G>
    concept Grid2D =
        Grid<G> &&
        requires(G& g, int x, int y, std::array<int,2>& coords, int q){
            { g.f(x, y, q) }                -> std::same_as<double&>;
            { std::as_const(g).f(x, y, q) } -> std::same_as<double>;
            { g.f_new(coords, q) }          -> std::same_as<double&>;
            { g.nx() }                      -> std::same_as<int>;
            { g.ny() }                      -> std::same_as<int>;
        };

    template <typename G>
    concept Grid3D =
        Grid<G> &&
        requires(G& g, int x, int y, int z, std::array<int,3>& coords, int q){
            { g.f(x, y, z, q) }                -> std::same_as<double&>;
            { std::as_const(g).f(x, y, z, q) } -> std::same_as<double>;
            { g.f_new(coords, q) }             -> std::same_as<double&>;
            { g.nx() }                         -> std::same_as<int>;
            { g.ny() }                         -> std::same_as<int>;
            { g.nz() }                         -> std::same_as<int>;
        };

} /* lbm::grid */
