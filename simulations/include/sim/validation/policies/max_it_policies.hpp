#pragma once

#include <cstddef>
#include <lbm/types.hpp>
#include <tbx/math/pow.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>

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

    using GridConvergenceMaxIt = PowerLawMaxIt<2,  lbm::Coord>;
    using MachConvergenceMaxIt = PowerLawMaxIt<-1, lbm::Real>;

    template <ConvergenceKind CK> struct MaxItPolicy;
    template <> struct MaxItPolicy<ConvergenceKind::GridRefinement> { using policy = GridConvergenceMaxIt; };
    template <> struct MaxItPolicy<ConvergenceKind::MachNumber>     { using policy = MachConvergenceMaxIt; };

} // namespace sim::validation