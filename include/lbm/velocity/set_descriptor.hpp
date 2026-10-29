#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/constants/constants.hpp>
#include <lbm/velocity/detail/generators.hpp>
#include <lbm/velocity/detail/weights_set.hpp>
#include <lbm/velocity/detail/extract_directions.hpp>

namespace lbm::velocity {

    template <
        Dim D_,
        LatticeSize Q_,
        std::array<detail::GeneratorKind, (Q_-1)/2> Gens,
        detail::LatticeWeights Weights,
        Real CS2_ = constants::cs2
    >
    struct SetDescriptor {
        static constexpr Dim         D   = D_;
        static constexpr LatticeSize Q   = Q_;
        static constexpr Real        CS2 = CS2_;      
        
        static constexpr DirectionSet<D, Q> directions = detail::extractDirectionSet<D, Q>(Gens);
        static constexpr WeightsSet<Q>      weights    = detail::extractWeightsSet(directions, Weights);
        static constexpr OppIndices<Q>      opp        = detail::extractOppIndices(/*TODO*/);
    };

} // namespace lbm::velocity