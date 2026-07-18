#pragma once

#include <alias.hpp>
#include <array>

namespace lbm::velocity::detail {

    template <VelIndex Q>
    [[nodiscard]] constexpr bool checkOpposite1D(
        const std::array<VelComp, Q>& cx,
        const std::array<VelIndex, Q>& opp){

        for(VelIndex q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q])
                return false;
        return true;
    }


    template <VelIndex Q>
    [[nodiscard]] constexpr bool checkOpposite2D(
        const std::array<VelComp, Q>& cx, const std::array<VelComp, Q>& cy,
        const std::array<VelIndex, Q>& opp){

        for(VelIndex q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q] || cy[opp[q]] != -cy[q])
                return false;
        return true;
    }


    template <VelIndex Q>
    [[nodiscard]] constexpr bool checkOpposite3D(
        const std::array<VelComp, Q>& cx, const std::array<VelComp, Q>& cy, const std::array<VelComp, Q>& cz,
        const std::array<VelIndex, Q>& opp){
        for(VelIndex q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q] || cy[opp[q]] != -cy[q] || cz[opp[q]] != -cz[q])
                return false;
        return true;
    }

} // namespace lbm::velocity::detail