#pragma once

#include <vector>

#include <alias.hpp>
#include <velocity/velocity.hpp>

namespace lbm::moments {

    template <velocity::VelocitySet VS>
    constexpr Real computePressure(Real rho) noexcept {
        return VS::CS2 * rho;
    }

    // Scrivere un operator* anche per vector*scalar dentro linalg, ma come si può evitare il doppio ciclo in quel modo?
    template <velocity::VelocitySet VS>
    std::vector<Real> computePressureField(const std::vector<Real>& rho_grid) noexcept {
        std::vector<Real> pressure_grid;
        pressure_grid.reserve(rho_grid.size());
        for(Index node_idx{}; node_idx < GridSize(rho_grid.size()); ++node_idx)
            pressure_grid[node_idx] = VS::CS2 * rho_grid[node_idx];
        return pressure_grid;
    }

} // namespace lbm::moments