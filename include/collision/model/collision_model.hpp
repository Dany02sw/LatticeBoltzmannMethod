#pragma once

#include <alias.hpp>
#include <grids/grids.hpp>
#include <velocity/validation.hpp>
#include <moments/moments.hpp>
#include <forcing/forcing.hpp>

namespace lbm::collision {

    template <velocity::VelocitySet VS, typename EQ, typename OP, 
              typename FORCE = force::NoForcing<VS>>
    class CollisionModel{

        public:
            
            explicit CollisionModel(EQ eq_, OP op_) :
                eq{std::move(eq_)}, collisional_operator{std::move(op_)} {}

            template<grid::Grid G>
            void collide(G& g, Index idx){
                const moments::MacroState<VS::D> macro_state = computeDensityAndVelocity(g, idx);
                const Populations<VS::Q>         f_eq        = computeEquilibriumDistribution(macro_state);
                applyCollisionOperator(g, idx, f_eq);
                applySourceTerm(g, macro_state, idx); 
            }

        private:
            EQ    eq;
            OP    collisional_operator;
            FORCE forcing_scheme;

            template<grid::Grid G>
            moments::MacroState<VS::D> computeDensityAndVelocity(G& g, Index idx) const {
                auto [rho, u_raw] = moments::computeMoments<VS>(g, idx);
                return {rho, forcing_scheme.correctVelocity(u_raw, rho, idx)}; // modificare per correggere in place?
            }

            Populations<VS::Q> computeEquilibriumDistribution(const moments::MacroState<VS::D>& ms) const {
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