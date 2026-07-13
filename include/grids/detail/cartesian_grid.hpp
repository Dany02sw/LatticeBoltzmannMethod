#pragma once

#include <vector>
#include <array>

#include <velocity/validation.hpp>
#include <grids/detail/partitioned_grid_buffer.hpp>
#include <grids/detail/grid_buffer.hpp>

namespace lbm::grid {

    
    template <velocity::VelocitySet VS, int D = VS::D>
    class CartesianGrid;

    template <velocity::VelocitySet1D VS>
    class CartesianGrid<VS, 1> : public GridBuffer{
        private:
            const int nx_;

            int index(int x, int q) const { return x*Q + q; }

        public:

            static constexpr int Q = VS::Q;
            
            explicit CartesianGrid(int nx) :
                GridBuffer(nx*Q),
                nx_{nx} {}

            int nx() const { return nx_; }

            std::array<int, 1> idxToCoords(int flat_node_idx) const { return {flat_node_idx}; }

            double  f(int x, int q) const { return this->f_[index(x, q)]; }
            double& f(int x, int q)       { return this->f_[index(x, q)]; }

            double& f_new(int x, int q)   { return this->f_new_[index(x, q)]; }
            double& f_new(std::array<int,1> coords, int q) { 
                return this->f_new_[index(coords[0], q)];
            } 
    };

    template <velocity::VelocitySet2D VS>
    class CartesianGrid<VS, 2> : public PartitionedGridBuffer<VS::Q>{
        private:

            const int nx_;
            const int ny_;

            int index(int x, int y, int q) const { return (x*ny_ + y)*Q + q; }

        public:

            static constexpr int Q = VS::Q; 

            explicit CartesianGrid(int nx, int ny) :
                PartitionedGridBuffer<Q>(nx*ny*Q, nx*ny),
                nx_{nx}, ny_{ny} {}

            int nx() const { return nx_; }
            int ny() const { return ny_; }

            std::array<int,2> idxToCoords(int flat_node_idx) const {
                return {flat_node_idx / ny_, flat_node_idx % ny_};
            }

            double  f(int x, int y, int q) const { return this->f_[index(x, y, q)]; }
            double& f(int x, int y, int q)       { return this->f_[index(x, y, q)]; }

            double& f_new(int x, int y, int q)   { return this->f_new_[index(x, y, q)]; }
            double& f_new(std::array<int,2> coords, int q) { 
                return this->f_new_[index(coords[0], coords[1], q)];
            } 
    };

    template <velocity::VelocitySet3D VS>
    class CartesianGrid<VS, 3> : public PartitionedGridBuffer<VS::Q>{
        private:
            const int nx_;
            const int ny_;
            const int nz_;

            int index(int x, int y, int z, int q) const { return ((x*ny_ + y)*nz_ + z)*Q + q; } // clear recursive pattern over dimensions

        public:
            static constexpr int Q = VS::Q; 

            explicit CartesianGrid(int nx, int ny, int nz) :
                PartitionedGridBuffer<Q>(nx*ny*nz*Q, nx*ny*nz),
                nx_{nx}, ny_{ny}, nz_{nz} {}

            int nx() const { return nx_; }
            int ny() const { return ny_; }
            int nz() const { return nz_; }

            std::array<int, 3> idxToCoords(int flat_node_idx) const{
                return {flat_node_idx / (nz_*ny_), (flat_node_idx / nz_) % ny_, flat_node_idx % nz_};
            }

            double  f(int x, int y, int z, int q) const { return this->f_[index(x, y, z, q)]; } 
            double& f(int x, int y, int z, int q)       { return this->f_[index(x, y, z, q)]; }
            
            double& f_new(int x, int y, int z, int q)   { return this->f_new_[index(x, y, z, q)]; }
            double& f_new(std::array<int,3> coords, int q) { 
                return this->f_new_[index(coords[0], coords[1], coords[2], q)];
            } 
        
    };

} // namespace lbm::grid