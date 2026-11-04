#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/fields/fields.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/equilibrium/compute_distribution.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/moments/compute_macro_state.hpp>
#include <lbm/linalg/operators/inner.hpp>


namespace lbm::solver::detail {

    template <
        velocity::VelocitySet                               VS,
        equilibrium::EquilibriumPolicy                      EqPolicy, 
        forcing::ForcingScheme<VS>                          Force,
        collision::CollisionalOperator<VS, Force, EqPolicy> CollOp
    >
    class CollisionStep {
        public:
            explicit CollisionStep(
                EqPolicy eq_policy,
                CollOp collisional_operator,
                Force forcing_scheme,
                grid::PopulationsBuffer<VS::Q>& populations,
                grid::MacroStateBuffer<VS::D>& macro_state
            ) :
                eq_policy_{std::move(eq_policy)},
                collisional_operator_{std::move(collisional_operator)},
                forcing_scheme_{std::move(forcing_scheme)},
                populations_{populations},
                macro_state_{macro_state} {}


            void collide(Index idx) {
                const Field<VS::D> force            = forcing_scheme_.evalForceAtIndex(idx);
                const moments::MacroState<VS::D> ms = computeDensityAndVelocity(idx, force);
                macro_state_.storeMacroState(idx, ms.rho, ms.u);
                const Real u2_over_2cs2 = HC::one_over_two_times_cs2 * linalg::inner(ms.u, ms.u);
                collisional_operator_.template apply<Force>(populations_.f_new(idx), populations_.f(idx), ms, u2_over_2cs2, force, eq_policy_); 
            }


            [[nodiscard]] Populations<VS::Q> computeInitialEquilibriumDistribution(Real rho_0, const Field<VS::D>& u_0) const noexcept {
                return equilibrium::computeDistribution<VS>(eq_policy_, rho_0, u_0);
            }


            [[nodiscard]] moments::MacroState<VS::D> computeDensityAndVelocity(Index idx, const Field<VS::D>& force) const noexcept {
                moments::MacroState<VS::D> ms = moments::computeMacroState<VS>(populations_.f(idx));
                forcing_scheme_.correctVelocity(ms.u, ms.one_over_rho, force);
                return ms;
            }
            

        private:
            EqPolicy eq_policy_;
            CollOp   collisional_operator_;
            Force    forcing_scheme_;

            grid::PopulationsBuffer<VS::Q>& populations_;
            grid::MacroStateBuffer<VS::D>&  macro_state_;

            using HC = velocity::HermiteConstants<VS>;

    };

} // namespace lbm::solver::detail