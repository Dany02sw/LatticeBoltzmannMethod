#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/moments/moments.hpp>
#include <lbm/forcing/forcing.hpp>

namespace lbm::collision {

    template <
        velocity::VelocitySet VS,
        typename Eq,
        typename Op, 
        typename Force = force::NoForcing<VS>
    >
    class CollisionModel{
        public:
            explicit CollisionModel(Eq eq_, Op op_) :
                eq{std::move(eq_)}, collisional_operator{std::move(op_)} {}

            template<grid::Grid G>
            void collide(G& g, Index idx){
                const moments::MacroState<VS::D> macro_state = computeDensityAndVelocity(g, idx);
                const Populations<VS::Q>         f_eq        = computeEquilibriumDistribution(macro_state);
                applyCollisionOperator(g, idx, f_eq);
                applySourceTerm(g, macro_state, idx); 
            }

        private:
            Eq    eq;
            Op    collisional_operator;
            Force forcing_scheme;

            template<grid::Grid G>
            [[nodiscard]] moments::MacroState<VS::D> computeDensityAndVelocity(G& g, Index idx) const {
                auto [rho, u_raw] = moments::computeMoments<VS>(g, idx);
                return {rho, forcing_scheme.correctVelocity(u_raw, rho, idx)};
            }

            [[nodiscard]] Populations<VS::Q> computeEquilibriumDistribution(const moments::MacroState<VS::D>& ms) const {
                Populations<VS::Q> f_eq;
                eq.compute(ms.rho, ms.u, f_eq);
                return f_eq;
            }

            template<grid::Grid G>
            void applyCollisionOperator(G& g, Index idx, const Populations<VS::Q>& f_eq) const {
                collisional_operator.apply(g, idx, f_eq);
            }

            template<grid::Grid G>
            void applySourceTerm(G& g, const moments::MacroState<VS::D>& ms, Index idx) const {
                const Populations<VS::Q> src = forcing_scheme.sourceTerm(ms.u, idx);
                for(PopIndex q = 0; q < VS::Q; ++q)
                    g.f_new(idx, q) += src[q];
            }

    };

} // namespace lbm::collision