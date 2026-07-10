#pragma once

#include <bcs/detail/apply_sides_1d.hpp>
#include <bcs/detail/apply_sides_2d.hpp>
#include <bcs/detail/apply_sides_3d.hpp>
#include <grids/grids.hpp>

namespace lbm::bcs {

    template <int D, typename... Policies>
    struct DomainBC{
        using policies_tuple = std::tuple<Policies...>;
        policies_tuple policies;
    };

    template <typename Right, typename Left>
    struct DomainBC<1, Right, Left> {
        using policies_tuple = std::tuple<Right, Left>;
        policies_tuple policies;

        template<grid::Grid1D G>
        void apply(G& g) const{
            applyRight(g, std::get<0>(policies));
            applyLeft( g, std::get<1>(policies));
        }
    };

    template <typename Right, typename Top, typename Left, typename Bottom>
    struct DomainBC<2, Right, Top, Left, Bottom> {
        using policies_tuple = std::tuple<Right, Top, Left, Bottom>;
        policies_tuple policies;

        template<grid::Grid2D G>
        void apply(G& g) const{
            applyRight( g, std::get<0>(policies));
            applyTop(   g, std::get<1>(policies));
            applyLeft(  g, std::get<2>(policies));
            applyBottom(g, std::get<3>(policies));
        }
    };

    template <typename Right, typename Top, typename Left, typename Bottom, typename Front, typename Back>
    struct DomainBC<3, Right, Top, Left, Bottom, Front, Back> {
        using policies_tuple = std::tuple<Right, Top, Left, Bottom, Front, Back>;
        policies_tuple policies;

        template<grid::Grid3D G>
        void apply(G& g) const{
            applyRight( g, std::get<0>(policies));
            applyTop(   g, std::get<1>(policies));
            applyLeft(  g, std::get<2>(policies));
            applyBottom(g, std::get<3>(policies));
            applyFront( g, std::get<4>(policies));
            applyBack(  g, std::get<5>(policies));
        }
    };

} // namespace lbm::bcs
