#pragma once

#include <concepts>
#include <utility>
#include <vector>

#include <lbm/types.hpp>

namespace lbm::grid {

    template <typename G>
    concept Grid = requires(G& g, Index idx, PopIndex q){
        { g.swapBuffers() }            -> std::same_as<void>;
        { g.size() }                   -> std::same_as<BufferSize>;
        { g.rebuildIndexList() }       -> std::same_as<void>;
        { g.fluidNodes() }             -> std::same_as<const std::vector<Index>&>;
        { g.f(idx, q) }                -> std::same_as<Real&>;
        { std::as_const(g).f(idx, q) } -> std::same_as<Real>;
        { g.f_new(idx, q) }            -> std::same_as<Real&>;
        { g.densityField() }           -> std::same_as<const std::vector<Real>&>;
    };

    template <typename G>
    concept Grid1D =
        Grid<G> &&
        requires(G& g, Coords<1>& coords, Index idx){
            { g.nx() }              -> std::same_as<GridSize>;
            { g.nodeIndex(coords) } -> std::same_as<Index>;
            { g.idxToCoords(idx) }  -> std::same_as<Coords<1>>;
            { g.velocityField() }   -> std::same_as<const std::vector<Field<1>>&>;
        };

    template <typename G>
    concept Grid2D =
        Grid<G> &&
        requires(G& g, Coords<2>& coords, Index idx){
            { g.nx() }              -> std::same_as<GridSize>;
            { g.ny() }              -> std::same_as<GridSize>;
            { g.nodeIndex(coords) } -> std::same_as<Index>;
            { g.idxToCoords(idx) }  -> std::same_as<Coords<2>>;
            { g.velocityField() }   -> std::same_as<const std::vector<Field<2>>&>;
        };

    template <typename G>
    concept Grid3D =
        Grid<G> &&
        requires(G& g, Coords<3>& coords, Index idx){
            { g.nx() }              -> std::same_as<GridSize>;
            { g.ny() }              -> std::same_as<GridSize>;
            { g.nz() }              -> std::same_as<GridSize>;
            { g.nodeIndex(coords) } -> std::same_as<Index>;
            { g.idxToCoords(idx) }  -> std::same_as<Coords<3>>;
            { g.velocityField() }   -> std::same_as<const std::vector<Field<3>>&>;
        };
        
} // namespace lbm::grid