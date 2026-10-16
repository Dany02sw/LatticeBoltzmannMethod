#pragma once

#include <lbm/types.hpp>

namespace lbm::bcs::detail {
    
    struct Right  { static constexpr DirComp nx = 1, ny = 0, nz = 0; };
    struct Left   { static constexpr DirComp nx =-1, ny = 0, nz = 0; };
    struct Top    { static constexpr DirComp nx = 0, ny = 1, nz = 0; };
    struct Bottom { static constexpr DirComp nx = 0, ny =-1, nz = 0; };
    struct Front  { static constexpr DirComp nx = 0, ny = 0, nz = 1; };
    struct Back   { static constexpr DirComp nx = 0, ny = 0, nz =-1; };

} // namespace lbm::bcs::detail 