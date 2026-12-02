#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/utils/compute_viscosity_from_reynolds.hpp>

#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/features/periodic_domain_wave_number.hpp>


namespace sim::app::detail {

    template <validation::ConvergenceTestTraits Traits, std::invocable<lbm::Real, lbm::Real> DampingRateFn>
    [[nodiscard]] constexpr lbm::Iteration calibrateMaxItBase(
        lbm::Real Re, lbm::Real target_exponent, DampingRateFn&& damping_rate
    ) noexcept {
        const auto [n_base, u_base] = validation::latticeDomainParameters<Traits>(Traits::ref_base_value);
        const lbm::Real nu_base = lbm::utils::computeViscosityFromReynolds(u_base, n_base, Re);
        const lbm::Real k_base  = features::periodicDomainWaveNumber(n_base);
        return lbm::Iteration(target_exponent / damping_rate(nu_base, k_base));
    }

} // namespace sim::app::detail