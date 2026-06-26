#pragma once

#include <vector>

#include "detail/grid_buffer.hpp"

namespace lbm::grid {

    /// @brief Declaration of the template class for cartesian grid. Row major storage.
    /// @tparam D dimension
    /// @tparam Q number of velocities
    template <int D, int Q>
    class CartesianGrid;

    template <int Q>
    class CartesianGrid<1, Q> : public GridBuffer{
        private:
            const int nx_;

            int index(int x, int q) const { return x*Q + q; }

        public:
            static constexpr int velocities = Q;

            explicit CartesianGrid(int nx) :
                GridBuffer(nx*Q),
                nx_{nx}, f_(nx*Q, 0.0){}

            int nx() const { return nx_; }

            double  f(int x, int q) const { return f_[index(x, q)]; }
            double& f(int x, int q)       { return f_[index(x, q)]; }

            double& f_new(int x, int q)       { return f_new_[index(x, q)]; }
    };

    template <int Q>
    class CartesianGrid<2, Q> : public GridBuffer{
        private:
            const int nx_;
            const int ny_;

            int index(int x, int y, int q) const { return (x*ny_ + y)*Q + q; }

        public:
            static constexpr int velocities = Q; 

            explicit CartesianGrid(int nx, int ny) :
                GridBuffer(nx*ny*Q),
                nx_{nx}, ny_{ny}{}

            int nx() const { return nx_; }
            int ny() const { return ny_; }

            double  f(int x, int y, int q) const { return f_[index(x, y, q)]; }
            double& f(int x, int y, int q)       { return f_[index(x, y, q)]; }

            double& f_new(int x, int y, int q)       { return f_new_[index(x, y, q)]; }
    };

    template <int Q>
    class CartesianGrid<3, Q> : public GridBuffer{
        private:
            const int nx_;
            const int ny_;
            const int nz_;

            int index(int x, int y, int z, int q) const { return ((x*ny_ + y)*nz_ + z)*Q + q; } // clear recursive pattern over dimensions

        public:
            static constexpr int velocities = Q;

            explicit CartesianGrid(int nx, int ny, int nz) :
                GridBuffer(nx*ny*nz*Q),
                nx_{nx}, ny_{ny}, nz_{nz}{}

            int nx() const { return nx_; }
            int ny() const { return ny_; }
            int nz() const { return nz_; }

            double  f(int x, int y, int z, int q) const { return f_[index(x, y, z, q)]; } 
            double& f(int x, int y, int z, int q)       { return f_[index(x, y, z, q)]; }
            
            double& f_new(int x, int y, int z, int q)       { return f_new_[index(x, y, z, q)]; } 
        
    };

} /* lbm::grid */