#pragma once

#include <cmath>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

#include <sim/physics.hpp>
#include <sim/steady_state_run_settings.hpp>
#include <sim/validation/convergence_kind.hpp>
#include <sim/validation/nu_policies.hpp>
#include <sim/validation/max_it_policies.hpp>
#include <sim/validation/x_ref_policies.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>


namespace sim::validation {

    template <typename NuP, typename MaxItP, typename XRefP>
    struct RefinementPolicies {
        NuP    nu;
        MaxItP max_it;
        XRefP  x_ref;
    };


    namespace detail {

        template <typename T>
        concept RefBaseValueProvider = requires {
            T::ref_base_value;
        };
    
        template <ConvergenceKind CK, RefBaseValueProvider Traits>
        [[nodiscard]] constexpr auto makeNuPolicy(lbm::Real Re) noexcept {
            const auto [n, u] = latticeDomainParameters<Traits>(Traits::ref_base_value);
            return typename NuPolicy<CK>::policy{u, n, Re};
        }

        template <ConvergenceKind CK, RefBaseValueProvider Traits>
        [[nodiscard]] constexpr auto makeMaxItPolicy(lbm::Iteration max_it_base) noexcept {
            return typename MaxItPolicy<CK>::policy{max_it_base, Traits::ref_base_value};
        }

        template <ConvergenceKind CK, lbm::velocity::VelocitySet VS>
        [[nodiscard]] constexpr auto makeXRefPolicy(lbm::Real reference_length) noexcept {
            if constexpr (CK == ConvergenceKind::GridRefinement)
                return typename XRefPolicy<CK>::policy{reference_length};
            else
                return typename XRefPolicy<CK>::policy{std::sqrt(VS::CS2)};
        }
    
    } // namespace detail


    template <ConvergenceKind CK, detail::RefBaseValueProvider Traits, lbm::velocity::VelocitySet VS>
    [[nodiscard]] constexpr auto makeRefinementPolicies(
        const Physics<VS::D>&         physics,
        const SteadyStateRunSettings& settings,
        lbm::Real                     reference_length = lbm::Real(1)
    ) noexcept {
        return RefinementPolicies{
            .nu     = detail::makeNuPolicy<CK, Traits>(physics.Re),
            .max_it = detail::makeMaxItPolicy<CK, Traits>(settings.max_it_base),
            .x_ref  = detail::makeXRefPolicy<CK, VS>(reference_length)
        };
    }

} // namespace sim::validation