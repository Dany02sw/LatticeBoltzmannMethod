#pragma once

#include <array>

namespace lbm::velocity::detail {

    template <int Q>
    constexpr bool checkOpposite1D(const std::array<int, Q>& cx, const std::array<int, Q>& opp){
        for(int q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q])
                return false;
        return true;
    }


    template <int Q>
    constexpr bool checkOpposite2D(
        const std::array<int, Q>& cx, const std::array<int, Q>& cy,
        const std::array<int, Q>& opp){
        for(int q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q] || cy[opp[q]] != -cy[q])
                return false;
        return true;
    }


    template <int Q>
    constexpr bool checkOpposite3D(
        const std::array<int, Q>& cx, const std::array<int, Q>& cy, const std::array<int, Q>& cz,
        const std::array<int, Q>& opp){
        for(int q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q] || cy[opp[q]] != -cy[q] || cz[opp[q]] != -cz[q])
                return false;
        return true;
    }

} // namespace lbm::velocity::detail