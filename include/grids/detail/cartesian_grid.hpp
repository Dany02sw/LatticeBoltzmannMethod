#pragma once

#include <vector>
#include <array>

#include <velocity/validation.hpp>
#include <grids/detail/partitioned_grid_buffer.hpp>
#include <grids/detail/grid_buffer.hpp>
#include <grids/detail/compute_fluid_nodes.hpp>

namespace lbm::grid {

    
    template <velocity::VelocitySet VS, int D = VS::D>
    class CartesianGrid;

    template <velocity::VelocitySet1D VS>
    class CartesianGrid<VS, 1> : public PartitionedGridBuffer<VS::Q>{
        private:
            const int nx_;

        public:
            static constexpr int Q = VS::Q;
            
            explicit CartesianGrid(int nx) :
                PartitionedGridBuffer<Q>(nx*Q),
                nx_{nx} {
                    rebuildIndexList();
                }

            int nx() const { return nx_; }

            int nodeIndex(const std::array<int, 1>& coords)   const { return coords[0]; }
            std::array<int, 1> idxToCoords(int flat_node_idx) const { return {flat_node_idx}; }
            void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }
    };

    template <velocity::VelocitySet2D VS>
    class CartesianGrid<VS, 2> : public PartitionedGridBuffer<VS::Q>{
        private:
            const int nx_;
            const int ny_;

        public:
            static constexpr int Q = VS::Q; 

            explicit CartesianGrid(int nx, int ny) :
                PartitionedGridBuffer<Q>(nx*ny*Q),
                nx_{nx}, ny_{ny} {
                    rebuildIndexList();
                }

            int nx() const { return nx_; }
            int ny() const { return ny_; }

            int nodeIndex(const std::array<int, 2>& coords) const {
                const int x = coords[0];
                const int y = coords[1];
                return x*ny_ + y;
            }
            std::array<int,2> idxToCoords(int flat_node_idx) const {
                return {flat_node_idx / ny_, flat_node_idx % ny_};
            }
            void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }
    };

    template <velocity::VelocitySet3D VS>
    class CartesianGrid<VS, 3> : public PartitionedGridBuffer<VS::Q>{
        private:
            const int nx_;
            const int ny_;
            const int nz_;

        public:
            static constexpr int Q = VS::Q; 

            explicit CartesianGrid(int nx, int ny, int nz) :
                PartitionedGridBuffer<Q>(nx*ny*nz*Q),
                nx_{nx}, ny_{ny}, nz_{nz} {
                    rebuildIndexList();
                }

            int nx() const { return nx_; }
            int ny() const { return ny_; }
            int nz() const { return nz_; }

            int nodeIndex(const std::array<int, 3>& coords) const {
                const int x = coords[0];
                const int y = coords[1];
                const int z = coords[2];
                return (x*ny_ + y)*nz_ + z;
            }
            std::array<int, 3> idxToCoords(int flat_node_idx) const{
                return {flat_node_idx / (nz_*ny_), (flat_node_idx / nz_) % ny_, flat_node_idx % nz_};
            }
            void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }
    };

} // namespace lbm::grid