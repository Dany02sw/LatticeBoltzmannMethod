#pragma once

#include <concepts>

#include "../grids/grids.hpp"
#include "../velocity_sets/velocity_validation.hpp"

namespace lbm::solver {

    using namespace lbm;

    template <typename G, typename VS>
    concept CoherentGridAndVelocitySet = (
        (grid::Grid1D<G> && velocity::VelocitySet1D<VS>) || 
        (grid::Grid2D<G> && velocity::VelocitySet2D<VS>) || 
        (grid::Grid3D<G> && velocity::VelocitySet3D<VS>)
    ) && G::velocities == VS::Q;


    template <typename BCs, int D>
    concept DimensionAndBoundaryConditions = 
        requires { typename BCs::policies_tuple; } &&
        (std::tuple_size_v<typename BCs::policies_tuple> == 2*D);

} /* lbm::solver */