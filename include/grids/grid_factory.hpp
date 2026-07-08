#pragma once

#include <velocity_sets/velocity_validation.hpp>
#include <grids.hpp>

namespace lbm::grid {

    namespace detail {

        template <velocity::VelocitySet VS, Type GT>
        struct GridTypeExtractor{
            using GridType = lbm::grid::Traits<GT, VS::D, VS::Q>;
            using type     = typename GT::type;
        };

        template <velocity::VelocitySet VS, Type GT>
        using GridType = GridTypeExtractor<VS, GT>::type;
    } /* detail */

    // INTRODURRE MPI QUI
    // ARGOMENTO bs ??
    // PROBABILMENTE LA PARTE CON DETAIL E' INUTILE
    
    using namespace lbm;

    template <velocity::VelocitySet1D VS, Type GT>
    auto makeGrid(int nx){
        using Grid = detail::GridType<VS, GT>;
        Grid grid(nx);
        return grid;
    }

    template <velocity::VelocitySet2D VS, Type GT>
    auto makeGrid(int nx, int ny){
        using Grid = detail::GridType<VS, GT>;
        Grid grid(nx, ny);
        return grid;
    }

    template <velocity::VelocitySet3D VS, Type GT>
    auto makeGrid(int nx, int ny, int nz){
        using Grid = detail::GridType<VS, GT>
        Grid grid(nx, ny, nz);
        return grid;
    }

} /* lbm::grid */