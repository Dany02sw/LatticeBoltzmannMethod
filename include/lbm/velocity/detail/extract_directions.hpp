#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/generators.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>

namespace lbm::velocity::detail {

    template <Dim D, LatticeSize Q>
    [[nodiscard]] consteval DirectionSet<D, Q> extractDirectionSet(const std::array<GeneratorKind, pair_counts<Q>>& generators) {
        checkUniqueGenerators<Q>(generators);
        using linalg::operator-;
        DirectionSet<D, Q> result;
        result[0] = Generators::getRest<D>();
        for (PopIndex n = 0; n < pair_counts<Q>; ++n) {
            const PopIndex q = 2*n + 1;
            result[q]        = Generators::get<D>(generators[n]);
            result[q+1]      = - result[q];
        }
        return result;
    }


    template <LatticeSize Q>
    [[nodiscard]] consteval OppIndices<Q> extractOppIndices() noexcept {
        OppIndices<Q> result;
        result[0] = 0;
        for (PopIndex n = 0; n < pair_counts<Q>; ++n) {
            const PopIndex q = 2*n + 1;
            result[q]        = q + 1;
            result[q+1]      = q;
        }
        return result;
    }


} // namespace lbm::velocity::detail