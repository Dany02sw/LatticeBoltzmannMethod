#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/generators.hpp>
#include <lbm/velocity/detail/generators_traits.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>

namespace lbm::velocity::detail {

    template <Dim D, LatticeSize N>
    [[nodiscard]] consteval auto extractDirectionSet(const std::array<GeneratorKind, N>& generators) {
        checkUniqueGenerators(generators);
        using linalg::operator-;
        DirectionSet<D, lattice_size<N>> result;
        result[0] = Generators::getRest<D>();
        for (PopIndex n = 0; n < N; ++n) {
            const PopIndex q = 2*n + 1;
            result[q]        = Generators::get<D>(generators[n]);
            result[q+1]      = - result[q];
        }
        return result;
    }


    template <LatticeSize N>
    [[nodiscard]] consteval auto extractOppIndices() noexcept {
        OppIndices<lattice_size<N>> result;
        result[0] = 0;
        for (PopIndex n = 0; n < N; ++n) {
            const PopIndex q = 2*n + 1;
            result[q]        = q + 1;
            result[q+1]      = q;
        }
        return result;
    }


} // namespace lbm::velocity::detail