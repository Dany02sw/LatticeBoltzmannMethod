#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::moments {
    
    template <velocity::VelocitySet VS>
    [[nodiscard]] GridBuffer<Real> computePressureField(const GridBuffer<Real>& rho_grid) {
        GridBuffer<Real> pressure_grid;
        pressure_grid.reserve(rho_grid.size());
        for(Index node_idx = 0; node_idx < GridVolume(rho_grid.size()); ++node_idx)
            pressure_grid[node_idx] = VS::CS2 * rho_grid[node_idx];
        return pressure_grid;
    }

} // namespace lbm::moments