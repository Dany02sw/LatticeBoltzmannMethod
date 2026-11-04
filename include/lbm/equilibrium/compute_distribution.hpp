#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/equilibrium/evaluate_at_q.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/velocity/linalg/c_dot.hpp>


namespace lbm::equilibrium {

    namespace detail {
    
        template <velocity::VelocitySet VS, EquilibriumPolicy EqPolicy, PopIndex... Qs>
        [[nodiscard]] constexpr Populations<VS::Q> computeDistributionImpl(
            const EqPolicy& eq_policy,
            Real rho, const Field<VS::D>& u,
            std::index_sequence<Qs...>
        ) noexcept {
            using HC = velocity::HermiteConstants<VS>;
            const Real u2_over_2cs2 = HC::one_over_two_times_cs2 * linalg::inner(u, u);
            return Populations<VS::Q>{
                eq_policy.compute0(rho, u2_over_2cs2),
                evaluateAtQ<VS, Qs + 1>(rho, u, u2_over_2cs2, eq_policy).f_eq...
            };
        }
    
    } // namespace detail


    template <velocity::VelocitySet VS, EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr Populations<VS::Q> computeDistribution(
        const EqPolicy& eq_policy,
        Real rho, const Field<VS::D>& u
    ) noexcept {
        return detail::computeDistributionImpl<VS>(eq_policy, rho, u, std::make_index_sequence<VS::Q - 1>{});
    }

} // namespace lbm::equilibrium