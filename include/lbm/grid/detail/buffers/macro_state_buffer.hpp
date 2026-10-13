#pragma once

#include <vector>

#include <lbm/types.hpp>
#include <lbm/moments/moments.hpp>

namespace lbm::grid::detail {

    template <Dim D>
    class MacroStateBuffer {
        public:
            explicit MacroStateBuffer(BufferSize number_of_nodes) noexcept {
                rho_grid.resize(number_of_nodes);
                u_grid.resize(number_of_nodes);
            }

            void storeMacroState(Index node_idx, Real rho_node, const Field<D>& u_node) noexcept {
                rho_grid[node_idx] = rho_node;
                u_grid[node_idx]   = u_node;
            }

            [[nodiscard]] const std::vector<Real>&     densityField()  const noexcept { return rho_grid; }
            [[nodiscard]] const std::vector<Field<D>>& velocityField() const noexcept { return u_grid; }

        private:
            std::vector<Real>     rho_grid;
            std::vector<Field<D>> u_grid;

    };

} // namespace lbm::grid::detail