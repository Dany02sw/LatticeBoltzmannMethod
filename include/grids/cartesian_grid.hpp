#pragma once

#include <vector>

namespace lbm::grid {

/// @brief Declaration of the template class for cartesian grid
/// @tparam D dimension
/// @tparam Q number of velocities
template <int D, int Q>
class CartesianGrid;

template <int Q>
class CartesianGrid<1, Q>{
    private:
        const int nx_;
        const std::vector<double> f_;

    public:
        explicit CartesianGrid(int nx) :
            nx_{nx}, f_(nx*Q, 0.0) {}

        int nx() const { return nx_; }

        double f(int x, int q) const { return f[x*Q + q]; }
        double& f(int x, int q) { return f[x*Q + q]; }
};

template <int Q>
class CartesianGrid<2, Q>{


};

template <int Q>
class CartesianGrid<3, Q>{

    
};

} /* lbm::grid */