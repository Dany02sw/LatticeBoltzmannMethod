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

} /* lbm::solver */