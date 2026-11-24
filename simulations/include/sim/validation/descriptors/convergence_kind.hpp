#pragma once

#include <sim/validation/concepts.hpp>

namespace sim::validation {

    enum class ConvergenceKind { GridRefinement, MachNumber };

    template <ConvergenceKind CK_>
    struct ConvergenceKindProvider {
        static constexpr ConvergenceKind kind = CK_;
    };
    
    template <ConvergenceKind CK, RefinementsRangeProvider Range, RefinementsTraitsProvider Traits>
    struct TestTraits :
        public ConvergenceKindProvider<CK>,
        public Range,
        public Traits {};

} // namespace sim::validation