#pragma once

namespace sim::validation {

    enum class ConvergenceKind { GridRefinement, MachNumber };
    
    template <ConvergenceKind CK> struct TestTraits;

} // namespace sim::validation