#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/detail/buffers/partitioned_grid_buffer.hpp>
#include <lbm/grid/detail/buffers/macro_state_buffer.hpp>
#include <lbm/grid/detail/helpers/compute_fluid_nodes.hpp>
#include <lbm/grid/models/cartesian_grid/cartesian_grid_fwd.hpp>

namespace lbm::grid {

    template <velocity::VelocitySet1D VS>
    class CartesianGrid<VS, 1> :
        public detail::PartitionedGridBuffer<VS::Q>,
        public detail::MacroStateBuffer<VS::D> {
            public:
                static constexpr LatticeSize Q = VS::Q;
                
                explicit CartesianGrid(GridSize nx) :
                    detail::PartitionedGridBuffer<Q>(nx*Q),
                    detail::MacroStateBuffer<VS::D>(nx),
                    nx_{nx} {
                        rebuildIndexList();
                    }

                [[nodiscard]] GridSize nx() const noexcept { return nx_; }

                [[nodiscard]] Index nodeIndex(const Coords<1>& coords)   const noexcept { return coords[0]; }
                [[nodiscard]] Coords<1> idxToCoords(Index flat_node_idx) const noexcept { return {flat_node_idx}; }
                void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }

            private:
                const GridSize nx_;
    };

} // namespace lbm::grid