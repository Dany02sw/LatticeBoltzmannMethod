#pragma once

#include <cmath>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

#include <sim/setup/physics.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/validation/descriptors/time_scale_kind.hpp>
#include <sim/validation/policies/nu_policies.hpp>
#include <sim/validation/policies/max_it_policies.hpp>
#include <sim/validation/policies/x_ref_policies.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>


namespace sim::validation {

    template <typename NuP, typename MaxItP, typename XRefP>
    struct RefinementPolicies {
        NuP    nu;
        MaxItP max_it;
        XRefP  x_ref;
    };


    namespace detail {

        template <ConvergenceTraits Traits>
        [[nodiscard]] constexpr auto makeNuPolicy(lbm::Real Re) noexcept {
            const auto [n, u] = latticeDomainParameters<Traits>(Traits::ref_base_value);
            return typename NuPolicy<Traits::kind>::policy{u, n, Re};
        }

        template <ConvergenceTraits Traits>
        [[nodiscard]] constexpr auto makeMaxItPolicy(lbm::Iteration max_it_base) noexcept {
            return typename MaxItPolicy<Traits::kind, Traits::time_scale>::policy{max_it_base, Traits::ref_base_value};
        }

        template <ConvergenceKind CK, lbm::velocity::VelocitySet VS>
        [[nodiscard]] constexpr auto makeXRefPolicy(lbm::Real reference_length) noexcept {
            if constexpr (CK == ConvergenceKind::GridRefinement)
                return typename XRefPolicy<CK>::policy{reference_length};
            else
                return typename XRefPolicy<CK>::policy{std::sqrt(VS::CS2)};
        }
    
    } // namespace detail


    template <ConvergenceTraits Traits, lbm::velocity::VelocitySet VS>
    [[nodiscard]] constexpr auto makeRefinementPolicies(
        const setup::Physics<VS::D>& physics,
        lbm::Iteration               max_it_base,
        lbm::Real                    reference_length = lbm::Real(1)
    ) noexcept {
        return RefinementPolicies{
            .nu     = detail::makeNuPolicy<Traits>(physics.Re),
            .max_it = detail::makeMaxItPolicy<Traits>(max_it_base),
            .x_ref  = detail::makeXRefPolicy<Traits::kind, VS>(reference_length)
        };
    }

} // namespace sim::validation