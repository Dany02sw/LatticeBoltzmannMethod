#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grids/detail/partitioned_grid_buffer.hpp>
#include <lbm/grids/detail/macro_state_buffer.hpp>
#include <lbm/grids/detail/compute_fluid_nodes.hpp>
#include <lbm/grids/models/block_grid/block_grid_fwd.hpp>

namespace lbm::grid {

    template <velocity::VelocitySet2D VS>
    class BlockGrid<VS, 2> :
        public detail::PartitionedGridBuffer<VS::Q>,
        public detail::MacroStateBuffer<VS::D> {
            public:
                static constexpr LatticeSize Q = VS::Q;

                explicit BlockGrid(GridSize nx, GridSize ny, GridSize bs = 8) :
                    detail::PartitionedGridBuffer<Q>(computeNumberOfNodes(nx, ny, bs) * Q),
                    detail::MacroStateBuffer<VS::D>(computeNumberOfNodes(nx, ny, bs)),
                    nx_{nx}, bx_{(nx + bs - 1)/bs},
                    ny_{ny}, by_{(ny + bs - 1)/bs},
                    block_size{bs}, block_size_squared{bs*bs}{
                        rebuildIndexList();
                    }  // more memory allocation to cover cases where nx and ny are not multiple of bs and to cover therefore out of memory behaviours

                [[nodiscard]] GridSize nx() const noexcept { return nx_; } 
                [[nodiscard]] GridSize ny() const noexcept { return ny_; }
                [[nodiscard]] GridSize bx() const noexcept { return bx_; }
                [[nodiscard]] GridSize by() const noexcept { return by_; }

                [[nodiscard]] GridSize blockSize() const noexcept { return block_size; }

                [[nodiscard]] Index nodeIndex(const Coords<2>& coords) const noexcept {
                    const Coord x = coords[0];
                    const Coord y = coords[1];

                    const Coord block_x = x / block_size;
                    const Coord block_y = y / block_size;

                    const Coord base_offset = (block_x*by_ + block_y)*block_size_squared;
                    const Coord x_offset    = x % block_size;
                    const Coord y_offset    = y % block_size;

                    return base_offset + x_offset*block_size + y_offset;
                }
                [[nodiscard]] Coords<2> idxToCoords(Index flat_node_idx) const noexcept {

                    const Coord block_idx = flat_node_idx / block_size_squared;
                    const Coord local_idx = flat_node_idx % block_size_squared;

                    const Coord block_idx_x = block_idx / by_;
                    const Coord block_idx_y = block_idx % by_;

                    const Coord local_x = local_idx / block_size;
                    const Coord local_y = local_idx % block_size;
                    
                    return {
                        block_idx_x*block_size + local_x,
                        block_idx_y*block_size + local_y
                    };
                }
                void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }

            private:
                const GridSize nx_, bx_;
                const GridSize ny_, by_;
                const GridSize block_size, block_size_squared;

                [[nodiscard]] static constexpr BufferSize computeNumberOfNodes(GridSize nx, GridSize ny, GridSize bs) noexcept {
                    return ((nx + bs -1)/bs) * ((ny + bs - 1)/bs) * (bs*bs);
                }
    };

} // namespace lbm::grid