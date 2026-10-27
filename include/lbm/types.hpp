#pragma once

#include <cstddef>
#include <array>
#include <vector>

namespace lbm {

    using Index       = std::ptrdiff_t; // general index type (to use inside grid indexing for instance)
    using BufferSize  = std::ptrdiff_t; // alias for a dimension of the general buffer(it can be used also for the total grid size if it is big)
    using GridVolume  = std::ptrdiff_t; // alias for a dimension of the spatial grid(it can be used either for one cartesian size or for the whole grid size)
    using Coord       = std::ptrdiff_t; // alias for indexing of single coordinates x, y, z
    using TimeIndex   = std::ptrdiff_t; // alias for indexing time iterations inside the solver
    using IterIndex   = std::ptrdiff_t; // alias for indexing pseudo-time iterations inside the solver
    using DimIndex    = int;

    using Real        = double;         // real numbers (float, double, long double)
    using DirComp     = int;            // component of a discrete velocity direction (-1, 0, 1 for standard lattices)
    using PopIndex    = std::size_t;    // index over the Q populations/directions (d2q9 --> q = 0,...,8, d3q27 --> q = 0,...,26)
    using Dim         = std::size_t;    // alias for physical dimension (Dim = 1, 2, 3)
    using LatticeSize = std::size_t;    // alias for the number of discrete populations/directions of a lattice (Q = 3, 5, 9, 7, 15, 19, 27, ...)

    template<Dim D>         using Field       = std::array<Real,    D>; // physical fields (D = 1, 2, 3)
    template<LatticeSize Q> using Populations = std::array<Real,    Q>; // velocity populations field (Q = 3, 5, 9, 7, 15, ...)
    template<Dim D>         using Coords      = std::array<Coord,   D>; // alias for coordinate arrays ({x, y, z})
    template<Dim D>         using PhysCoords  = Field<D>;
    template<Dim D>         using Direction   = std::array<DirComp, D>; // components of the velocity vector ({cx}, {cx, cy}, {cx, cy, cz})
    
    template <Dim D, LatticeSize Q> using DirectionSet = std::array<Direction<D>, Q>;
    template <LatticeSize Q>        using WeightsSet   = std::array<Real,         Q>;
    template <LatticeSize Q>        using OppIndices   = std::array<PopIndex,     Q>;

    template <typename T> using GridBuffer = std::vector<T>;

} // namespace lbm