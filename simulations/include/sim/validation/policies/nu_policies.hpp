#pragma once

#include <lbm/types.hpp>
#include <lbm/utils/compute_viscosity_from_reynolds.hpp>

#include <sim/validation/descriptors/convergence_kind.hpp>


namespace sim::validation {

    class GridConvergenceNu {
        public:
            explicit GridConvergenceNu(lbm::Real u_fixed, lbm::Coord n_base, lbm::Real Re) noexcept :
                nu_{lbm::utils::computeViscosityFromReynolds(u_fixed, n_base, Re)} {}

            [[nodiscard]] constexpr lbm::Real operator()(lbm::Real) const noexcept { return nu_; }

        private:
            lbm::Real nu_;
    };


    class MachConvergenceNu {
        public:
            explicit MachConvergenceNu(lbm::Real, lbm::Coord n_fixed, lbm::Real Re) noexcept :
                n_fixed_{n_fixed}, Re_{Re} {}

            [[nodiscard]] constexpr lbm::Real operator()(lbm::Real u_ref) const noexcept {
                return lbm::utils::computeViscosityFromReynolds(u_ref, n_fixed_, Re_);
            }

        private:
            lbm::Coord n_fixed_;
            lbm::Real  Re_;
    };


    template <ConvergenceKind CK> struct NuPolicy;
    template <> struct NuPolicy<ConvergenceKind::GridRefinement> { using policy = GridConvergenceNu; };
    template <> struct NuPolicy<ConvergenceKind::MachNumber>     { using policy = MachConvergenceNu; };

} // namespace sim::validation