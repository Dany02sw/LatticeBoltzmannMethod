#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/constants/constants.hpp>
#include <lbm/velocity/detail/generators.hpp>
#include <lbm/velocity/detail/weights_set.hpp>
#include <lbm/velocity/detail/extract_directions.hpp>

namespace lbm::velocity::detail {

    template <
        Dim D_,
        LatticeSize Q_,
        std::array<GeneratorKind, pair_counts<Q_>> Gens,
        LatticeWeights Weights,
        Real CS2_ = constants::cs2
    >
    struct SetDescriptor {
        static constexpr Dim         D   = D_;
        static constexpr LatticeSize Q   = Q_;
        static constexpr Real        CS2 = CS2_;   
        
        static constexpr LatticeSize num_generators = pair_counts<Q_>;
        
        static constexpr DirectionSet<D, Q> directions = extractDirectionSet<D, Q>(Gens);
        static constexpr WeightsSet<Q>      weights    = extractWeightsSet(directions, Weights);
        static constexpr OppIndices<Q>      opp        = extractOppIndices<Q>();
    };

} // namespace lbm::velocity::detail