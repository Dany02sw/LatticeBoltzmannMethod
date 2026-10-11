#pragma once

#include <alias.hpp>
#include <velocity/validation.hpp>
#include <grids/detail/partitioned_grid_buffer.hpp>
#include <grids/detail/macro_state_buffer.hpp>
#include <grids/detail/grid_buffer.hpp>
#include <grids/detail/compute_fluid_nodes.hpp>

namespace lbm::grid {

    template <velocity::VelocitySet VS, Dim D = VS::D>
    class CartesianGrid;

    template <velocity::VelocitySet1D VS>
    class CartesianGrid<VS, 1> :
    public detail::PartitionedGridBuffer<VS::Q>,
    public detail::MacroStateBuffer<VS::D>{
        private:
            const GridSize nx_;

        public:
            static constexpr LatticeSize Q = VS::Q;
            
            explicit CartesianGrid(GridSize nx) :
                detail::PartitionedGridBuffer<Q>(nx*Q),
                detail::MacroStateBuffer<VS::D>(nx),
                nx_{nx} {
                    rebuildIndexList();
                }

            GridSize nx() const noexcept { return nx_; }

            Index nodeIndex(const Coords<1>& coords)   const noexcept { return coords[0]; }
            Coords<1> idxToCoords(Index flat_node_idx) const noexcept { return {flat_node_idx}; }
            void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }
    };

    template <velocity::VelocitySet2D VS>
    class CartesianGrid<VS, 2> :
    public detail::PartitionedGridBuffer<VS::Q>,
    public detail::MacroStateBuffer<VS::D>{
        private:
            const GridSize nx_;
            const GridSize ny_;

        public:
            static constexpr LatticeSize Q = VS::Q; 

            explicit CartesianGrid(GridSize nx, GridSize ny) :
                detail::PartitionedGridBuffer<Q>(nx*ny*Q),
                detail::MacroStateBuffer<VS::D>(nx*ny),
                nx_{nx}, ny_{ny} {
                    rebuildIndexList();
                }

            GridSize nx() const noexcept { return nx_; }
            GridSize ny() const noexcept { return ny_; }

            Index nodeIndex(const Coords<2>& coords) const noexcept {
                const Coord x = coords[0];
                const Coord y = coords[1];
                return x*ny_ + y;
            }
            Coords<2> idxToCoords(Index flat_node_idx) const noexcept {
                return {flat_node_idx / ny_, flat_node_idx % ny_};
            }
            void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }
    };

    template <velocity::VelocitySet3D VS>
    class CartesianGrid<VS, 3> :
    public detail::PartitionedGridBuffer<VS::Q>,
    public detail::MacroStateBuffer<VS::D>{
        private:
            const GridSize nx_;
            const GridSize ny_;
            const GridSize nz_;

        public:
            static constexpr LatticeSize Q = VS::Q; 

            explicit CartesianGrid(GridSize nx, GridSize ny, GridSize nz) :
                detail::PartitionedGridBuffer<Q>(nx*ny*nz*Q),
                detail::MacroStateBuffer<VS::D>(nx*ny*nz),
                nx_{nx}, ny_{ny}, nz_{nz} {
                    rebuildIndexList();
                }

            GridSize nx() const noexcept { return nx_; }
            GridSize ny() const noexcept { return ny_; }
            GridSize nz() const noexcept { return nz_; }

            Index nodeIndex(const Coords<3>& coords) const noexcept {
                const Coord x = coords[0];
                const Coord y = coords[1];
                const Coord z = coords[2];
                return (x*ny_ + y)*nz_ + z;
            }
            Coords<3> idxToCoords(Index flat_node_idx) const noexcept {
                return {flat_node_idx / (nz_*ny_), (flat_node_idx / nz_) % ny_, flat_node_idx % nz_};
            }
            void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }
    };

} // namespace lbm::grid