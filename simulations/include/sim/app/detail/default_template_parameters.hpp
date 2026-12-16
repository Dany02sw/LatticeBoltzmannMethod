#pragma once

#include <cstddef>
#include <lbm/types.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

namespace sim::app::detail {

    template <lbm::Dim D> using DefaultLayout = lbm::grid::CartesianLayout<D>;

    inline constexpr std::size_t default_flow_axis = 0;
    inline constexpr std::size_t default_wave_axis = default_flow_axis;

    inline constexpr std::size_t default_wall_axis = 1;
    inline constexpr std::size_t default_cosh_axis = default_wall_axis;

    inline constexpr std::size_t default_fourier_n_terms = 50;

} // namespace sim::app::detail