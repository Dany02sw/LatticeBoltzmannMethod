#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>
#include <lbm/collision/operators/detail/forcing_helpers.hpp>


namespace lbm::collision::detail {

    [[nodiscard]] constexpr Real relaxTerm(Real value, Real target, Real omega) noexcept {
        return omega * (value - target);
    }


    [[nodiscard]] constexpr Real relax(Real value, Real target, Real omega) noexcept {
        return value - relaxTerm(value, target, omega);
    }


    template <velocity::VelocitySet VS, forcing::ForcingScheme<VS> Forcing, PopIndex Qq>
    [[nodiscard]] constexpr Real relaxWithForcing(
        Real f, Real f_eq, Real omega,
        Real forcing_weight, const Field<VS::D>& u, Real cu_over_cs2, const Field<VS::D>& force_at_idx
    ) noexcept {
        Real result = relax(f, f_eq, omega);
        if constexpr (forcing::is_active_forcing_scheme_v<Forcing>)
            result += forcingContribution(forcing_weight, Forcing::template computeSourceTerm<Qq>(u, cu_over_cs2, force_at_idx));
        return result;
    }


    template <velocity::VelocitySet VS, forcing::ForcingScheme<VS> Forcing>
    [[nodiscard]] constexpr Real relaxWithForcing0(
        Real f, Real f_eq, Real omega,
        Real forcing_weight, const Field<VS::D>& u, const Field<VS::D>& force_at_idx
    ) noexcept {
        Real result = relax(f, f_eq, omega);
        if constexpr (forcing::is_active_forcing_scheme_v<Forcing>)
            result += forcingContribution(forcing_weight, Forcing::computeSourceTerm0(u, force_at_idx));
        return result;
    }

} // namespace lbm::collision::detail