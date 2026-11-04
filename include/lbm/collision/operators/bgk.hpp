#pragma once

#include <span>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/operators/detail/relax.hpp>
#include <lbm/collision/operators/detail/forcing_helpers.hpp>
#include <lbm/collision/operators/detail/bgk_step_helpers.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>
#include <lbm/utils/compute_omega_from_viscosity.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/moments/macro_state.hpp>


namespace lbm::collision {

    template <velocity::VelocitySet VS>
    class BGKOperator {
        public: 
            explicit BGKOperator(Real omega) noexcept :
                omega_{omega},
                one_minus_half_omega_{detail::forcingWeight(omega)} {}

            [[nodiscard]] static BGKOperator fromViscosity(Real nu) noexcept {
                return BGKOperator{utils::computeOmegaFromViscosity<VS>(nu)};
            }
            

            template <forcing::ForcingScheme<VS> Forcing, equilibrium::EquilibriumPolicy EqPolicy>
            void apply(
                std::span<Real, VS::Q> f_new, std::span<const Real, VS::Q> f,
                const moments::MacroState<VS::D>& ms, Real u2_over_2cs2,
                const Field<VS::D>& force, const EqPolicy& eq_policy
            ) const noexcept {
                applyImpl<Forcing, EqPolicy>(f_new, f, ms, u2_over_2cs2, force, eq_policy, std::make_index_sequence<VS::Q - 1>{});
            }

        private: 
            const Real omega_;
            const Real one_minus_half_omega_;

            
            template <forcing::ForcingScheme<VS> Forcing, equilibrium::EquilibriumPolicy EqPolicy, PopIndex... Qs>
            void applyImpl(
                std::span<Real, VS::Q> f_new, std::span<const Real, VS::Q> f,
                const moments::MacroState<VS::D>& ms, Real u2_over_2cs2,
                const Field<VS::D>& force, const EqPolicy& eq_policy,
                std::index_sequence<Qs...>
            ) const noexcept {
                f_new[0] = detail::bgkStep0<VS, Forcing>(
                        f[0], omega_, one_minus_half_omega_, force,
                        ms, u2_over_2cs2, eq_policy
                    );
                (applyStep<Forcing, Qs+1>(f_new, f, ms, u2_over_2cs2, force, eq_policy), ...);
            }


            template <forcing::ForcingScheme<VS> Forcing, PopIndex Qq, equilibrium::EquilibriumPolicy EqPolicy>
            void applyStep(
                std::span<Real, VS::Q> f_new, std::span<const Real, VS::Q> f,
                const moments::MacroState<VS::D>& ms, Real u2_over_2cs2,
                const Field<VS::D>& force, const EqPolicy& eq_policy
            ) const noexcept {
                const auto [cu_over_cs2, f_eq] = detail::precomputeForCollision<VS, Qq>(ms, u2_over_2cs2, eq_policy);
                f_new[Qq] = detail::relaxWithForcing<VS, Forcing, Qq>(
                    f[Qq], f_eq, omega_,
                    one_minus_half_omega_, ms.u, cu_over_cs2, force
                );
            }
    };
    
} // namespace lbm::collision