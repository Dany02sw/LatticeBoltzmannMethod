#pragma once

#include <array>

#include <tbx/linalg/operators/elementwise/subtraction.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/generators.hpp>
#include <lbm/velocity/detail/generators_traits.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>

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
        using tbx::linalg::operator-;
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


    template <Dim D, LatticeSize N>
    struct GensSplitQs {
        std::array<PopIndex, D>     axis_q;
        std::array<PopIndex, N - D> others_q;
    };

    template <Dim D, LatticeSize N>
    [[nodiscard]] consteval auto extractGeneratorsSplitIndices(
        const std::array<GeneratorKind, N>& generators,
        const std::array<PopIndex, N>& generators_q
    ) noexcept {
        GensSplitQs<D, N> gens_split_qs;
        Index others_curr_idx = 0;
        for (PopIndex n = 0; n < N; ++n) {
            switch (generators[n]) {
                case GeneratorKind::E1: gens_split_qs.axis_q[0] = generators_q[n]; break;
                case GeneratorKind::E2: gens_split_qs.axis_q[1] = generators_q[n]; break;
                case GeneratorKind::E3: gens_split_qs.axis_q[2] = generators_q[n]; break;
                default: gens_split_qs.others_q[others_curr_idx++] = generators_q[n];
            }
        }
        return gens_split_qs;
    }

} // namespace lbm::velocity::detail