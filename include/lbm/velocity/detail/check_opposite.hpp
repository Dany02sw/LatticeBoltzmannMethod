#pragma once

#include <lbm/types.hpp>

namespace lbm::velocity::detail {

    template <Dim D>
    [[nodiscard]] consteval bool isOpposite(const Direction<D>& a, const Direction<D>& b) {
        for (Dim d = 0; d < D; ++d)
            if (a[d] != - b[d]) return false;
        return true;
    }

    
    template <Dim D, LatticeSize Q>
    [[nodiscard]] consteval bool checkOpposite(
        const DirectionSet<D, Q>& dirs,
        const OppIndices<Q>& opp
    ) {
        for (PopIndex q = 1; q < Q; ++q)
            if(!isOpposite<D>(dirs[opp[q]], dirs[q]))
                return false;
        return true;
    }


} // namespace lbm::velocity::detail