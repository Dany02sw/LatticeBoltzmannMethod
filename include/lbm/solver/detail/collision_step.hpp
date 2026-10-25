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
        CollisionalOperator<VS>        CollOp, 
        force::ForcingScheme<VS>       Force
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
                const moments::MacroState<VS::D> ms = computeDensityAndVelocity(idx);
                macro_state_.storeMacroState(idx, ms.rho, ms.u);
                const Populations<VS::Q> f_eq = computeEquilibriumDistribution(ms);
                applyCollisionOperator(idx, f_eq);
                applySourceTerm(ms, idx); 
            }

            [[nodiscard]] Populations<VS::Q> computeInitialEquilibriumDistribution(Real rho_0, const Field<VS::D>& u_0) const noexcept {
                const moments::MacroState<VS::D> ms_0{
                    .rho = rho_0,
                    .u   = u_0
                };
                return computeEquilibriumDistribution(ms_0);
            }

            [[nodiscard]] moments::MacroState<VS::D> computeDensityAndVelocity(Index idx) const noexcept {
                auto [rho, u_raw] = moments::computeMoments<VS>(populations_, idx);
                return {
                    .rho = rho,
                    .u   = forcing_scheme_.correctVelocity(u_raw, rho, idx)
                };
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


            void applyCollisionOperator(Index idx, const Populations<VS::Q>& f_eq) {
                collisional_operator_.apply(populations_.f_new(idx), populations_.f(idx), f_eq);
            }


            void applySourceTerm(const moments::MacroState<VS::D>& ms, Index idx) {
                const Populations<VS::Q> src = forcing_scheme_.computeSourceTerm(ms.u, idx);
                for(PopIndex q = 0; q < VS::Q; ++q)
                    populations_.f_new(idx, q) += src[q];
            }

    };

} // namespace lbm::collision