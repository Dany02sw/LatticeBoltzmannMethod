#pragma once

#include <array>


namespace lbm::velocity{

/**
 * D3Q19 velocity set — 3D, 19 directions.
 * 
 * Index layout:
 * TODO
 */
struct D3Q19 {
    static constexpr int D = 3;
    static constexpr int Q = 19;
    static constexpr std::array<double, 19> weights = {
        /*todo*/
    };
    static constexpr std::array<int, 19> cx  = {/*todo*/};
    static constexpr std::array<int, 19> cy  = {/*todo*/};
    static constexpr std::array<int, 19> cz  = {/*todo*/};
    static constexpr std::array<int, 19> opp = {/*todo*/};
};

} /*lbm::velocity*/
