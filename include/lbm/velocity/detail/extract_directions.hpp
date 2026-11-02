#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/generators.hpp>
#include <lbm/velocity/detail/generators_traits.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>

namespace lbm::velocity::detail {

    template <LatticeSize N>
    [[nodiscard]] consteval auto extractGeneratorsIndices() noexcept {
        std::array<PopIndex, N> result;
        for (PopIndex n = 0; n < N; ++n)
            result[n] = 2*n + 1;
        return result;
    }


    template <Dim D, LatticeSize N>
    [[nodiscard]] consteval auto extractDirectionSet(
        const std::array<GeneratorKind, N>& generators,
        const std::array<PopIndex, N>& generators_q
    ) {
        checkUniqueGenerators(generators);
        using linalg::operator-;
        DirectionSet<D, lattice_size<N>> result;
        result[0] = Generators::getRest<D>();
        for (PopIndex n = 0; n < N; ++n) {
            const PopIndex q = generators_q[n];
            result[q]        = Generators::get<D>(generators[n]);
            result[q+1]      = - result[q];
        }
        return result;
    }


    

    template <LatticeSize N>
    [[nodiscard]] consteval auto extractOppIndices(const std::array<PopIndex, N>& generators_q) noexcept {
        OppIndices<lattice_size<N>> result;
        result[0] = 0;
        for (const PopIndex q : generators_q) {
            result[q]        = q + 1;
            result[q+1]      = q;
        }
        return result;
    }



} // namespace lbm::velocity::detail