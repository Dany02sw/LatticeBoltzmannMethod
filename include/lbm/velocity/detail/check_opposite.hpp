#pragma once

#include <array>
#include <lbm/types.hpp>

namespace lbm::velocity::detail {

    template <LatticeSize Q>
    [[nodiscard]] constexpr bool checkOpposite1D(
        const std::array<DirComp, Q>& cx,
        const std::array<PopIndex, Q>& opp){

        for(PopIndex q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q])
                return false;
        return true;
    }


    template <LatticeSize Q>
    [[nodiscard]] constexpr bool checkOpposite2D(
        const std::array<DirComp, Q>& cx, const std::array<DirComp, Q>& cy,
        const std::array<PopIndex, Q>& opp){

        for(PopIndex q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q] || cy[opp[q]] != -cy[q])
                return false;
        return true;
    }


    template <LatticeSize Q>
    [[nodiscard]] constexpr bool checkOpposite3D(
        const std::array<DirComp, Q>& cx, const std::array<DirComp, Q>& cy, const std::array<DirComp, Q>& cz,
        const std::array<PopIndex, Q>& opp){
        for(PopIndex q = 1; q < Q; ++q)
            if(cx[opp[q]] != -cx[q] || cy[opp[q]] != -cy[q] || cz[opp[q]] != -cz[q])
                return false;
        return true;
    }

} // namespace lbm::velocity::detail