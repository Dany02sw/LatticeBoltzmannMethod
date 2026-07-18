#pragma once

#include <cstddef>
#include <array>

namespace lbm {

    using Index    = std::ptrdiff_t; // general index type (to use inside grid indexing for instance)
    using Real     = double; // real numbers ( float , double, long double )
    using Coord    = int; // alias for indexing of single coordinates x, y, z
    using VelComp  = int; // alias for components of vector c( which is -1, 0, 1 for standard latices )
    using VelIndex = int; // alias for q index ( d2q9 --> q = 9, d3q27 --> q = 27)
    using Dim      = int; // alias for mathematical dimension

    template<Dim D> using Field       = std::array<Real,    D>; // physical fields ( D = 1, 2, 3 )
    template<Dim Q> using Populations = std::array<Real,    Q>; // velocity populations field ( Q = 3, 5, 9, 7, 15, ... )
    template<Dim D> using Coords      = std::array<Coord,   D>; // alias for coordinate arrays ( {x, y, z} )
    template<Dim D> using Direction   = std::array<VelComp, D>; // alias for components of the velocity vector ( {cx}, {cx, cy}, {cx, cy, cz} )

} // namespace lbm