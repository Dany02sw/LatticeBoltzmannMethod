#pragma once

namespace lbm::bcs::detail {
    
    struct Right  { static constexpr int nx = 1, ny = 0, nz = 0; };
    struct Left   { static constexpr int nx =-1, ny = 0, nz = 0; };
    struct Top    { static constexpr int nx = 0, ny = 1, nz = 0; };
    struct Bottom { static constexpr int nx = 0, ny =-1, nz = 0; };
    struct Front  { static constexpr int nx = 0, ny = 0, nz = 1; };
    struct Back   { static constexpr int nx = 0, ny = 0, nz =-1; };

} // namespace lbm::bcs::detail 