#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/constants/constants.hpp>
#include <lbm/velocity/detail/generators_traits.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>
#include <lbm/velocity/detail/extract_weights_set.hpp>
#include <lbm/velocity/detail/extract_directions.hpp>


namespace lbm::velocity::detail {

    template <
        Dim D_,
        GeneratorArray auto Gens,
        LatticeWeights Weights,
        Real CS2_ = constants::cs2
    >
    struct SetDescriptor {
        static constexpr LatticeSize                          num_generators = Gens.size();
        static constexpr std::array<PopIndex, num_generators> generators_q   = extractGeneratorsIndices<num_generators>();

        static constexpr Dim         D   = D_;
        static constexpr LatticeSize Q   = lattice_size<num_generators>;
        static constexpr Real        CS2 = CS2_;   
        
        static constexpr DirectionSet<D, Q> c   = extractDirectionSet<D>(Gens, generators_q);
        static constexpr WeightsSet<Q>      w   = extractWeightsSet(c, Weights);
        static constexpr OppIndices<Q>      opp = extractOppIndices<num_generators>(generators_q);

        static constexpr GensSplitQs<D, num_generators> gens_split_qs = extractGeneratorsSplitIndices<D>(Gens, generators_q);
        
    };

} // namespace lbm::velocity::detail