#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/fields/fields.hpp>
#include <lbm/equilibrium/equilibrium.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/moments/moments.hpp>


namespace lbm::collision {

    template <
        velocity::VelocitySet          VS,
        equilibrium::EquilibriumPolicy EqPolicy, 
        force::ForcingScheme<VS>       Force,
        CollisionalOperator<VS, Force> CollOp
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
                const Field<VS::D> force_at_idx     = forcing_scheme_.evalForceAtIndex(idx);
                const moments::MacroState<VS::D> ms = computeDensityAndVelocity(idx, force_at_idx);
                macro_state_.storeMacroState(idx, ms.rho, ms.u);
                const Populations<VS::Q> f_eq = computeEquilibriumDistribution(ms);
                collisional_operator_.template apply<Force>(populations_.f_new(idx), populations_.f(idx), f_eq, ms.u, force_at_idx); 
            }

            [[nodiscard]] Populations<VS::Q> computeInitialEquilibriumDistribution(Real rho_0, const Field<VS::D>& u_0) const noexcept {
                const moments::MacroState<VS::D> ms_0{
                    .rho          = rho_0,
                    .one_over_rho = Real(1) / rho_0,
                    .u            = u_0
                };
                return computeEquilibriumDistribution(ms_0);
            }

            [[nodiscard]] moments::MacroState<VS::D> computeDensityAndVelocity(Index idx, const Field<VS::D>& force_at_idx) const noexcept {
                moments::MacroState<VS::D> ms = moments::computeMoments<VS>(populations_, idx);
                forcing_scheme_.correctVelocity(ms.u, ms.one_over_rho, force_at_idx);
                return ms;
            }
            

        private:
            equilibrium::Equilibrium<VS, EqPolicy> eq_policy_;
            CollOp collisional_operator_;
            Force  forcing_scheme_;

            grid::PopulationsBuffer<VS::Q>& populations_;
            grid::MacroStateBuffer<VS::D>&  macro_state_;


            [[nodiscard]] Populations<VS::Q> computeEquilibriumDistribution(const moments::MacroState<VS::D>& ms) const noexcept {
                Populations<VS::Q> f_eq;
                eq_policy_.compute(ms.rho, ms.u, f_eq);
                return f_eq;
            }

    };

} // namespace lbm::collision