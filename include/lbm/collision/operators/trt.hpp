#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::collision {

    namespace detail {

        struct SymAsymParts{
            Real sym;
            Real asym;
        };


        [[nodiscard]] constexpr SymAsymParts computeSymAndAsymParts(Real f, Real f_opp) noexcept {
            constexpr Real one_half = Real(0.5);
            return {
                .sym  = one_half * (f + f_opp),
                .asym = one_half * (f - f_opp)
            };
        }

    } // namespace detail      


    template <velocity::VelocitySet VS>
    class TRTOperator{
        public: 
            explicit TRTOperator(Real omega_plus_) noexcept :
                omega_plus{omega_plus_},
                omega_minus{(Real(16) - Real(8)*omega_plus_)/(Real(8) - omega_plus_)} {}

            explicit TRTOperator(Real omega_plus_, Real omega_minus_) noexcept :
                omega_plus{omega_plus_},
                omega_minus{omega_minus_} {}

            template <grid::Grid G>
            void apply(G& g, Index idx, const Populations<VS::Q>& f_eq) const noexcept {
                for(PopIndex q = 0; q < VS::Q; ++q){
                    const PopIndex q_opp = VS::opp[q];

                    const detail::SymAsymParts f_    = detail::computeSymAndAsymParts(g.f(idx, q), g.f(idx, q_opp));
                    const detail::SymAsymParts f_eq_ = detail::computeSymAndAsymParts(f_eq[q], f_eq[q_opp]);

                    g.f_new(idx, q) = g.f(idx, q) 
                                      - omega_plus*(f_.sym - f_eq_.sym)
                                      - omega_minus*(f_.asym - f_eq_.asym);
                }
            }

        private: 
            const Real omega_plus;
            const Real omega_minus;

    };
    
} // namespace lbm::collision