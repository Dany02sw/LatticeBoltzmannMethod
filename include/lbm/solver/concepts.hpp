#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::solver {

    template <typename G, typename VS>
    concept CoherentGridAndVelocitySet = (
        (grid::Grid1D<G> && velocity::VelocitySet1D<VS>) || 
        (grid::Grid2D<G> && velocity::VelocitySet2D<VS>) || 
        (grid::Grid3D<G> && velocity::VelocitySet3D<VS>)
    ) && G::Q == VS::Q;


    template <typename BCs, Dim D>
    concept DimensionAndBoundaryConditions = 
        requires { typename BCs::policies_tuple; } &&
        (std::tuple_size_v<typename BCs::policies_tuple> == 2*D);

} // namespace lbm::solver