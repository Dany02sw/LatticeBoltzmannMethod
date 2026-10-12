#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grids/detail/partitioned_grid_buffer.hpp>
#include <lbm/grids/detail/macro_state_buffer.hpp>
#include <lbm/grids/detail/compute_fluid_nodes.hpp>
#include <lbm/grids/models/cartesian_grid/cartesian_grid_fwd.hpp>

namespace lbm::grid {

    template <velocity::VelocitySet3D VS>
    class CartesianGrid<VS, 3> :
        public detail::PartitionedGridBuffer<VS::Q>,
        public detail::MacroStateBuffer<VS::D>{
            public:
                static constexpr LatticeSize Q = VS::Q; 

                explicit CartesianGrid(GridSize nx, GridSize ny, GridSize nz, GridSize) :
                    detail::PartitionedGridBuffer<Q>(nx*ny*nz*Q),
                    detail::MacroStateBuffer<VS::D>(nx*ny*nz),
                    nx_{nx}, ny_{ny}, nz_{nz} {
                        rebuildIndexList();
                    }

                [[nodiscard]] GridSize nx() const noexcept { return nx_; }
                [[nodiscard]] GridSize ny() const noexcept { return ny_; }
                [[nodiscard]] GridSize nz() const noexcept { return nz_; }

                [[nodiscard]] Index nodeIndex(const Coords<3>& coords) const noexcept {
                    const Coord x = coords[0];
                    const Coord y = coords[1];
                    const Coord z = coords[2];
                    return (x*ny_ + y)*nz_ + z;
                }
                [[nodiscard]] Coords<3> idxToCoords(Index flat_node_idx) const noexcept {
                    return {flat_node_idx / (nz_*ny_), (flat_node_idx / nz_) % ny_, flat_node_idx % nz_};
                }
                void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }

            private:
                const GridSize nx_;
                const GridSize ny_;
                const GridSize nz_;
    };

} // namespace lbm::grid