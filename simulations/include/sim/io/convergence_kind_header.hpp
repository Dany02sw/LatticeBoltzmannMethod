#pragma once

#include <string_view>
#include <stdexcept>
#include <sim/validation/descriptors/convergence_kind.hpp>

namespace sim::io {

    [[nodiscard]] inline constexpr std::string_view toStringView(validation::ConvergenceKind CK) {
        switch (CK) {
            case validation::ConvergenceKind::GridRefinement: return "Grid Refinement";
            case validation::ConvergenceKind::MachNumber:     return "Mach Number";
        }
        throw std::invalid_argument("Invalid Convergence Kind!");
    }

} // namespace sim::io