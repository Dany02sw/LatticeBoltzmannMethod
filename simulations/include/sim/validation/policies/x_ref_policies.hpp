#pragma once

#include <cstddef>
#include <lbm/types.hpp>
#include <tbx/math/pow.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>


namespace sim::validation {

    template <std::ptrdiff_t Exponent, typename RefType>
    [[nodiscard]] constexpr lbm::Real powerLawXRef(RefType ref, lbm::Real physical_value) noexcept {
        return tbx::math::pow<Exponent>(lbm::Real(physical_value / ref));
    }

    template <std::ptrdiff_t Exponent>
    class PowerLawXRef {
        public:
            explicit PowerLawXRef(lbm::Real physical_value) noexcept :
                physical_value_{physical_value} {}

            template <typename RefType> 
            [[nodiscard]] constexpr lbm::Real operator()(RefType ref) const noexcept {
                return powerLawXRef<Exponent>(ref, physical_value_);
            }

        private:
            lbm::Real physical_value_;
    };

    using UniformGridXRef = PowerLawXRef<1>;
    using MachXRef        = PowerLawXRef<-1>;


    template <ConvergenceKind CK> struct XRefPolicy;
    template <> struct XRefPolicy<ConvergenceKind::GridRefinement> { using policy = UniformGridXRef; };
    template <> struct XRefPolicy<ConvergenceKind::MachNumber>     { using policy = MachXRef;        };

} // namespace sim::validation