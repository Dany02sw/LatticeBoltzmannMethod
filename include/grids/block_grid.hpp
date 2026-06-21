#pragma once

#include <vector>

#include "grids/cartesian_grid.hpp"

namespace lbm::grid {
    
/// @brief Template class for block structure grid. Row major storage.
/// @tparam D 
/// @tparam Q 
template <int D, int Q>
class BlockGrid;

template<int Q>
class BlockGrid<1, Q> {
    static_assert(false, "BlockGrid<1,Q> is not supported, use CartesianGrid<1,Q> instead");
}; 


template <int Q>
class BlockGrid<2, Q>{
    private:
        const int nx_, bx_;
        const int ny_, by_;
        const int block_size, block_size_squared;
        std::vector<double> f_;

        int index(int x, int y, int q) const{

            const int block_x = x / block_size;
            const int block_y = y / block_size;

            const int base_offset = (block_x*by_ + block_y)*block_size_squared;
            const int x_offset    = x % block_size;
            const int y_offset    = y % block_size;

            return (base_offset + x_offset*block_size + y_offset)*Q + q;
        }

    public:
        static constexpr int velocities = Q;

        explicit BlockGrid(int nx, int ny, int bs = 8) :
            nx_{nx}, bx_{(nx + bs -1)/bs},
            ny_{ny}, by_{(ny + bs - 1)/bs},
            block_size{bs}, block_size_squared{bs*bs},
            f_(bx_*by_*block_size_squared*Q, 0.0) {}  // more memory allocation to cover cases where nx and ny are not multiple of bs and to cover therefore out of memory behaviours

        int nx() const { return nx_; } 
        int ny() const { return ny_; }
        int bx() const { return bx_; }
        int by() const { return by_; }
        int bs() const { return block_size; }

        double  f(int x, int y, int q) const { return f_[index(x, y, q)]; }
        double& f(int x, int y, int q)       { return f_[index(x, y, q)]; }
};


template <int Q>
class BlockGrid<3, Q>{
    private:
        const int nx_, bx_;
        const int ny_, by_;
        const int nz_, bz_;
        const int block_size, block_size_cube;
        std::vector<double> f_;

        int index(int x, int y, int z, int q) const{

            const int block_x = x / block_size;
            const int block_y = y / block_size;
            const int block_z = z / block_size;

            const int base_offset = ((block_x*by_ + block_y)*bz_ + block_z)*block_size_cube;
            const int x_offset    = x % block_size;
            const int y_offset    = y % block_size;
            const int z_offset    = z % block_size;

            return (base_offset + (x_offset*block_size + y_offset)*block_size + z_offset)*Q + q;
        }

    public:
        static constexpr int velocities = Q;

        explicit BlockGrid(int nx, int ny, int nz, int bs = 8) :
            nx_{nx}, bx_{(nx + bs -1)/bs},
            ny_{ny}, by_{(ny + bs - 1)/bs},
            nz_{nz}, bz_{(nz + bs - 1)/bs},
            block_size{bs}, block_size_cube{bs*bs*bs},
            f_(bx_*by_*bz_*block_size_cube*Q, 0.0) {}  // allocates bx*by*bz*bs³*Q to cover non-multiple nx,ny,nz

        int nx() const { return nx_; } 
        int ny() const { return ny_; }
        int nz() const { return nz_; }
        int bx() const { return bx_; }
        int by() const { return by_; }
        int bz() const { return bz_; }
        int bs() const { return block_size; }

        double  f(int x, int y, int z, int q) const { return f_[index(x, y, z, q)]; }
        double& f(int x, int y, int z, int q)       { return f_[index(x, y, z, q)]; }
};

} /* lbm::grid */