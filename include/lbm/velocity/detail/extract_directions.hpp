#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/generators.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>

namespace lbm::velocity::detail {

    template <Dim D, LatticeSize Q>
    [[nodiscard]] consteval DirectionSet<D, Q> extractDirectionSet(const std::array<GeneratorKind, (Q-1)/2>& generators) {
        using linalg::operator-;
        DirectionSet<D, Q> result;
        result[0] = Generators::getRest<D>();
        for (PopIndex n = 0; n < (Q-1)/2; ++n) {
            const PopIndex q = 2*n + 1;
            result[q]   = Generators::get<D>(generators[n]);
            result[q+1] = - result[q];
        }
        return result;
    }


} // namespace lbm::velocity::detail