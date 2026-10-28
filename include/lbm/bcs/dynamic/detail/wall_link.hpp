#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/streaming_link.hpp>

namespace lbm::bcs::detail {

    template <Dim D>
    struct WallLink {
        grid::StreamingLink indices;
        PhysCoords<D>       wall_coords;
    };

} // namespace lbm::bcs::detail