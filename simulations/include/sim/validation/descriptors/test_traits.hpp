#pragma once

#include <sim/validation/concepts.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/validation/descriptors/time_scale_kind.hpp>

namespace sim::validation {
    
    template <ConvergenceKind CK, TimeScaleKind TS, RefinementsRangeProvider Range, RefinementsTraitsProvider Traits>
    struct TestTraits :
        public ConvergenceKindProvider<CK>,
        public TimeScaleKindProvider<TS>,
        public Range,
        public Traits {};

} // namespace sim::validation