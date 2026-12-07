#pragma once

#include <string_view>
#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/io/detail/throw_invalid.hpp>

namespace sim::io {

    namespace detail {
    
        [[noreturn]] inline void throwInvalidConvergenceKind() {
            throwInvalid("Convergence Kind");
        }
    
    } // namespace detail

    [[nodiscard]] inline constexpr std::string_view toStringView(validation::ConvergenceKind CK) {
        switch (CK) {
            case validation::ConvergenceKind::GridRefinement: return "Grid Refinement";
            case validation::ConvergenceKind::MachNumber:     return "Mach Number";
        }
        detail::throwInvalidConvergenceKind();
    }

    [[nodiscard]] inline constexpr std::string_view xRefLabel(validation::ConvergenceKind ck) {
        switch (ck) {
            case validation::ConvergenceKind::GridRefinement: return "h";
            case validation::ConvergenceKind::MachNumber:     return "Ma";
        }
        detail::throwInvalidConvergenceKind();
    }

    [[nodiscard]] inline std::string convergenceHeader(validation::ConvergenceKind ck, std::string_view field_name) {
        return std::string(toStringView(ck)) + " - " + std::string(field_name);
    }
    
} // namespace sim::io