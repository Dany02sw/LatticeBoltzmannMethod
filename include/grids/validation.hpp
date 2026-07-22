#pragma once

#include <concepts>
#include <utility>
#include <array>
#include <vector>

#include <alias.hpp>

namespace lbm::grid {

    template <typename G>
    concept Grid = requires(G& g, Index idx, PopIndex q){
        { g.swapBuffers() }            -> std::same_as<void>;
        { g.size() }                   -> std::same_as<Index>;
        { g.rebuildIndexList() }       -> std::same_as<void>;
        { g.fluidNodes() }             -> std::same_as<const std::vector<int>&>;
        { g.f(idx, q) }                -> std::same_as<double&>;
        { std::as_const(g).f(idx, q) } -> std::same_as<double>;
        { g.f_new(idx, q) }            -> std::same_as<double&>;
    };

    template <typename G>
    concept Grid1D =
        Grid<G> &&
        requires(G& g, std::array<int,1>& coords, int idx){
            { g.nx() }              -> std::same_as<int>;
            { g.nodeIndex(coords) } -> std::same_as<int>;
            { g.idxToCoords(idx) }  -> std::same_as<std::array<int, 1>>;
        };

    template <typename G>
    concept Grid2D =
        Grid<G> &&
        requires(G& g, std::array<int,2>& coords, int idx){
            { g.nx() }              -> std::same_as<int>;
            { g.ny() }              -> std::same_as<int>;
            { g.nodeIndex(coords) } -> std::same_as<int>;
            { g.idxToCoords(idx) }  -> std::same_as<std::array<int, 2>>;
        };

    template <typename G>
    concept Grid3D =
        Grid<G> &&
        requires(G& g, std::array<int,3>& coords, int idx){
            { g.nx() }              -> std::same_as<int>;
            { g.ny() }              -> std::same_as<int>;
            { g.nz() }              -> std::same_as<int>;
            { g.nodeIndex(coords) } -> std::same_as<int>;
            { g.idxToCoords(idx) }  -> std::same_as<std::array<int, 3>>;
        };
        
} // namespace lbm::grid