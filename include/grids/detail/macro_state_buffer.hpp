#pragma once

#include <vector>

#include <alias.hpp>
#include <moments/moments.hpp>

namespace lbm::grid::detail {

    template <Dim D>
    class MacroStateBuffer {
        public:
            explicit MacroStateBuffer(BufferSize number_of_nodes) noexcept { // inizializzazione invece che reserve?
                rho_grid.reserve(number_of_nodes);
                rho_grid.resize(number_of_nodes);
                u_grid.reserve(number_of_nodes);
                u_grid.resize(number_of_nodes);
            }

            void storeMacroState(Index node_idx, Real rho_node, const Field<D>& u_node) noexcept {
                rho_grid[node_idx] = rho_node;
                u_node[node_idx]   = u_node; // serve l'assignment in linalg oppure una std::swap?
            }

            const std::vector<Real>& densityField()  const noexcept { return rho_grid; }
            const std::vector<Real>& velocityField() const noexcept { return u_grid; }

        private:
            std::vector<Real>     rho_grid;
            std::vector<Field<D>> u_grid;

    };

} // namespace lbm::grid::detail