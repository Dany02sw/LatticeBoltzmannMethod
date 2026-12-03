#pragma once

#include <cstddef>
#include <lbm/types.hpp>
#include <tbx/math/pow.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/validation/descriptors/time_scale_kind.hpp>

namespace sim::validation {

    template <std::ptrdiff_t Exponent, typename RefType>
    [[nodiscard]] constexpr lbm::Iteration powerLawMaxIt(
        lbm::Iteration max_it_base, RefType ref, RefType base 
    ) noexcept {
        return lbm::Iteration(max_it_base * tbx::math::pow<Exponent>(ref / base));
    }
    

    template <std::ptrdiff_t Exponent, typename RefType>
    class PowerLawMaxIt {
        public:
            explicit PowerLawMaxIt(lbm::Iteration max_it_base, RefType base) noexcept :
                max_it_base_{max_it_base}, base_{base} {}

            [[nodiscard]] lbm::Iteration operator()(RefType ref) const noexcept {
                return powerLawMaxIt<Exponent>(max_it_base_, ref, base_);
            }

        private:
            lbm::Iteration max_it_base_;
            RefType base_;
    };



    template <std::ptrdiff_t Exponent> using GridConvergenceMaxIt = PowerLawMaxIt<Exponent, lbm::Coord>;
    template <std::ptrdiff_t Exponent> using MachConvergenceMaxIt = PowerLawMaxIt<Exponent, lbm::Real>;

    
    template <ConvergenceKind CK, TimeScaleKind TS>
    struct MaxItPolicy;

    template <>
    struct MaxItPolicy<ConvergenceKind::GridRefinement, TimeScaleKind::Diffusive> {
        using policy = GridConvergenceMaxIt<2>;
    };
    template <>
    struct MaxItPolicy<ConvergenceKind::MachNumber, TimeScaleKind::Diffusive> {
        using policy = MachConvergenceMaxIt<-1>;
    };
    template <>
    struct MaxItPolicy<ConvergenceKind::GridRefinement, TimeScaleKind::Wave> {
        using policy = GridConvergenceMaxIt<1>;
    };

} // namespace sim::validation