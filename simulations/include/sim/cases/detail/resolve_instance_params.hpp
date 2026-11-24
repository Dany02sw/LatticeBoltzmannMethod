#pragma once

#include <lbm/types.hpp>

#include <sim/setup/lattice_instance_params.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/concepts.hpp>

namespace sim::cases::detail {

    template <
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    [[nodiscard]] constexpr setup::LatticeInstanceParams resolveInstanceParams(
        typename Traits::RefType ref, const NuP& nu_policy, const MaxItP& max_it_policy
    ) noexcept {
        const auto [n, u] = validation::latticeDomainParameters<Traits>(ref);
        const lbm::Real nu = nu_policy(u);
        const lbm::Iteration max_it = max_it_policy(ref);

        const setup::LatticeRunParams run { .n = n, .u = u, .max_it = max_it };
        return setup::LatticeInstanceParams{run, nu};
    }

} // namespace sim::cases::detail