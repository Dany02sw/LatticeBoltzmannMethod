#pragma once

#include <array>

#include <velocity/validation.hpp>
#include <grids/detail/partitioned_grid_buffer.hpp>
#include <grids/detail/compute_fluid_nodes.hpp>

namespace lbm::grid {
    
    template <velocity::VelocitySet VS, int D = VS::D>
    class BlockGrid;

    template<velocity::VelocitySet1D VS>
    class BlockGrid<VS, 1>{
        static_assert(sizeof(VS) == 0, "BlockGrid<1,Q> is not supported, use CartesianGrid<1,Q> instead");
    }; 


    template <velocity::VelocitySet2D VS>
    class BlockGrid<VS, 2> : public PartitionedGridBuffer<VS::Q>{
        private:
            const int nx_, bx_;
            const int ny_, by_;
            const int block_size, block_size_squared;

        public:
            static constexpr int Q = VS::Q;

            explicit BlockGrid(int nx, int ny, int bs = 8) :
                PartitionedGridBuffer<Q>(
                    ((nx + bs -1)/bs) * ((ny + bs - 1)/bs) * (bs*bs) * Q
                ),
                nx_{nx}, bx_{(nx + bs - 1)/bs},
                ny_{ny}, by_{(ny + bs - 1)/bs},
                block_size{bs}, block_size_squared{bs*bs}{
                    rebuildIndexList();
                }  // more memory allocation to cover cases where nx and ny are not multiple of bs and to cover therefore out of memory behaviours

            int nx() const { return nx_; } 
            int ny() const { return ny_; }
            int bx() const { return bx_; }
            int by() const { return by_; }

            int blockSize() const { return block_size; }

            int nodeIndex(const std::array<int, 2>& coords) const{
                const int x = coords[0];
                const int y = coords[1];

                const int block_x = x / block_size;
                const int block_y = y / block_size;

                const int base_offset = (block_x*by_ + block_y)*block_size_squared;
                const int x_offset    = x % block_size;
                const int y_offset    = y % block_size;

                return base_offset + x_offset*block_size + y_offset;
            }
            std::array<int, 2> idxToCoords(int flat_node_idx) const{

                const int block_idx = flat_node_idx / block_size_squared;
                const int local_idx = flat_node_idx % block_size_squared;

                const int block_idx_x = block_idx / by_;
                const int block_idx_y = block_idx % by_;

                const int local_x = local_idx / block_size;
                const int local_y = local_idx % block_size;
                
                return {
                    block_idx_x*block_size + local_x,
                    block_idx_y*block_size + local_y
                };
            }
            void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }
    };


    template <velocity::VelocitySet3D VS>
    class BlockGrid<VS, 3> : public PartitionedGridBuffer<VS::Q>{
        private:
            const int nx_, bx_;
            const int ny_, by_;
            const int nz_, bz_;
            const int block_size, block_size_squared, block_size_cube;

        public:
            static constexpr int Q = VS::Q;

            explicit BlockGrid(int nx, int ny, int nz, int bs = 8) :
                PartitionedGridBuffer<Q>(
                    ((nx + bs - 1)/bs) * ((ny + bs - 1)/bs) * ((nz + bs - 1)/bs) * (bs*bs*bs) * Q
                ), // allocates bx*by*bz*bs³*Q to cover non-multiple nx,ny,nz
                nx_{nx}, bx_{(nx + bs - 1)/bs},
                ny_{ny}, by_{(ny + bs - 1)/bs},
                nz_{nz}, bz_{(nz + bs - 1)/bs},
                block_size{bs}, block_size_squared{bs*bs}, block_size_cube{bs*bs*bs} {
                    rebuildIndexList();
                }  

            int nx() const { return nx_; } 
            int ny() const { return ny_; }
            int nz() const { return nz_; }
            int bx() const { return bx_; }
            int by() const { return by_; }
            int bz() const { return bz_; }

            int blockSize() const { return block_size; }

            int nodeIndex(const std::array<int, 3>& coords) const{
                const int x = coords[0];
                const int y = coords[1];
                const int z = coords[2];

                const int block_x = x / block_size;
                const int block_y = y / block_size;
                const int block_z = z / block_size;

                const int base_offset = ((block_x*by_ + block_y)*bz_ + block_z)*block_size_cube;
                const int x_offset    = x % block_size;
                const int y_offset    = y % block_size;
                const int z_offset    = z % block_size;

                return base_offset + (x_offset*block_size + y_offset)*block_size + z_offset;
            }
            std::array<int, 3> idxToCoords(int flat_node_idx) const{

                const int block_idx = flat_node_idx / block_size_cube;
                const int local_idx = flat_node_idx % block_size_cube;

                const int block_idx_x = block_idx / (bz_*by_);
                const int block_idx_y = (block_idx / bz_) % by_;
                const int block_idx_z = block_idx % bz_;

                const int local_x = local_idx / block_size_squared;
                const int local_y = (local_idx / block_size) % block_size;
                const int local_z = local_idx % block_size;
                
                return {
                    block_idx_x*block_size + local_x,
                    block_idx_y*block_size + local_y,
                    block_idx_z*block_size + local_z
                };
            }
            void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }

    };

} // namespace lbm::grid