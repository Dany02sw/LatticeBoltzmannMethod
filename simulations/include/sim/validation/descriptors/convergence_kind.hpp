#pragma once

namespace sim::validation {

    enum class ConvergenceKind { GridRefinement, MachNumber };

    template <ConvergenceKind CK>
    struct ConvergenceKindProvider {
        static constexpr ConvergenceKind kind = CK;
    };

} // namespace sim::validation