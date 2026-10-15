#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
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
            explicit CollisionStep(EqPolicy eq_policy, CollOp collisional_operator, Force forcing_scheme) :
                eq_policy_{std::move(eq_policy)},
                collisional_operator_{std::move(collisional_operator)},
                forcing_scheme_{std::move(forcing_scheme)} {}

            void collide(grid::PopulationsBuffer<VS::Q>& populations, Index idx){
                const moments::MacroState<VS::D> macro_state = computeDensityAndVelocity(populations, idx);
                const Populations<VS::Q>         f_eq        = computeEquilibriumDistribution(macro_state);
                applyCollisionOperator(populations, idx, f_eq);
                applySourceTerm(populations, macro_state, idx); 
            }

        private:
            equilibrium::Equilibrium<VS, EqPolicy> eq_policy_;
            CollOp collisional_operator_;
            Force  forcing_scheme_;

            [[nodiscard]] moments::MacroState<VS::D> computeDensityAndVelocity(
                grid::PopulationsBuffer<VS::Q>& populations,
                Index idx
            ) const {
                auto [rho, u_raw] = moments::computeMoments<VS>(populations, idx);
                return {
                    .rho = rho,
                    .u   = forcing_scheme_.correctVelocity(u_raw, rho, idx)
                };
            }

            [[nodiscard]] Populations<VS::Q> computeEquilibriumDistribution(const moments::MacroState<VS::D>& ms) const {
                Populations<VS::Q> f_eq;
                eq_policy_.compute(ms.rho, ms.u, f_eq);
                return f_eq;
            }


            void applyCollisionOperator(
                grid::PopulationsBuffer<VS::Q>& populations,
                Index idx,
                const Populations<VS::Q>& f_eq
            ) const {
                collisional_operator_.apply(populations.f_new(idx), populations.f(idx), f_eq);
            }


            void applySourceTerm(
                grid::PopulationsBuffer<VS::Q>& populations,
                const moments::MacroState<VS::D>& ms,
                Index idx
            ) const {
                const Populations<VS::Q> src = forcing_scheme_.computeSourceTerm(ms.u, idx);
                for(PopIndex q = 0; q < VS::Q; ++q)
                    populations.f_new(idx, q) += src[q];
            }

    };

} // namespace lbm::collision