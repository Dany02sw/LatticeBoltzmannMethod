#pragma once

#include <vector>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::moments {

    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Real computePressure(Real rho) noexcept {
        return VS::CS2 * rho;
    }

    
    template <velocity::VelocitySet VS>
    [[nodiscard]] std::vector<Real> computePressureField(const std::vector<Real>& rho_grid) noexcept {
        std::vector<Real> pressure_grid;
        pressure_grid.reserve(rho_grid.size());
        for(Index node_idx{}; node_idx < GridSize(rho_grid.size()); ++node_idx)
            pressure_grid[node_idx] = VS::CS2 * rho_grid[node_idx];
        return pressure_grid;
    }

} // namespace lbm::moments