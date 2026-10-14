#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/equilibrium/equilibrium.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/moments/moments.hpp>
#include <lbm/forcing/concepts.hpp>

namespace lbm::collision {

    template <
        velocity::VelocitySet VS,
        equilibrium::EquilibriumPolicy EqPolicy,
        typename Op, 
        typename Force
    >
    class CollisionModel{
        public:
            explicit CollisionModel(EqPolicy eq_, Op op_) :
                eq{std::move(eq_)}, collisional_operator{std::move(op_)} {}

            void collide(grid::PopulationsBuffer<VS::Q>& populations, Index idx){
                const moments::MacroState<VS::D> macro_state = computeDensityAndVelocity(populations, idx);
                const Populations<VS::Q>         f_eq        = computeEquilibriumDistribution(macro_state);
                applyCollisionOperator(populations, idx, f_eq);
                applySourceTerm(populations, macro_state, idx); 
            }

        private:
            equilibrium::Equilibrium<VS, EqPolicy> eq;
            Op    collisional_operator;
            Force forcing_scheme;

            [[nodiscard]] moments::MacroState<VS::D> computeDensityAndVelocity(
                grid::PopulationsBuffer<VS::Q>& populations,
                Index idx
            ) const {
                auto [rho, u_raw] = moments::computeMoments<VS>(populations, idx);
                return {
                    .rho = rho,
                    .u   = forcing_scheme.correctVelocity(u_raw, rho, idx)
                };
            }

            [[nodiscard]] Populations<VS::Q> computeEquilibriumDistribution(const moments::MacroState<VS::D>& ms) const {
                Populations<VS::Q> f_eq;
                eq.compute(ms.rho, ms.u, f_eq);
                return f_eq;
            }


            void applyCollisionOperator(
                grid::PopulationsBuffer<VS::Q>& populations,
                Index idx,
                const Populations<VS::Q>& f_eq
            ) const {
                collisional_operator.apply(populations, idx, f_eq);
            }


            void applySourceTerm(
                grid::PopulationsBuffer<VS::Q>& populations,
                const moments::MacroState<VS::D>& ms,
                Index idx
            ) const {
                const Populations<VS::Q> src = forcing_scheme.sourceTerm(ms.u, idx);
                for(PopIndex q = 0; q < VS::Q; ++q)
                    populations.f_new(idx, q) += src[q];
            }

    };

} // namespace lbm::collision