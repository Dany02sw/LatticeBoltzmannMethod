#pragma once

#include <span>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/operators/detail/relax.hpp>
#include <lbm/collision/operators/detail/forcing_weight.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>
#include <lbm/utils/compute_omega_from_viscosity.hpp>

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
    class TRTOperator {
        public: 
            explicit TRTOperator(Real omega_plus) noexcept :
                TRTOperator{omega_plus, computeOmegaMinus(omega_plus)} {}

            explicit TRTOperator(Real omega_plus, Real omega_minus) noexcept :
                omega_plus_{omega_plus},
                omega_minus_{omega_minus},
                one_minus_half_omega_plus_{detail::forcingWeight(omega_plus_)},
                one_minus_half_omega_minus_{detail::forcingWeight(omega_minus_)} {}

            [[nodiscard]] static TRTOperator fromViscosity(Real nu) noexcept {
                return TRTOperator{utils::computeOmegaFromViscosity<VS>(nu)};
            }

            [[nodiscard]] static TRTOperator fromViscosity(Real nu, Real omega_minus) noexcept {
                return TRTOperator{utils::computeOmegaFromViscosity<VS>(nu), omega_minus};
            }


            template <force::ForcingScheme<VS> Forcing>
            void apply(
                std::span<Real, VS::Q> f_new,
                std::span<const Real, VS::Q> f,
                const Populations<VS::Q>& f_eq
            ) const noexcept {
                f_new[0] = detail::relax(f[0], f_eq[0], omega_plus_);
                for (PopIndex n = 0; n < VS::num_generators; ++n) {
                    const PopIndex q     = 2 * n + 1;
                    const PopIndex q_opp = q + 1;

                    const detail::SymAsymParts f_parts    = detail::computeSymAndAsymParts(f[q],    f[q_opp]);
                    const detail::SymAsymParts f_eq_parts = detail::computeSymAndAsymParts(f_eq[q], f_eq[q_opp]);

                    runCore(f_new[q],     f_parts, f_eq_parts, Real(1));
                    runCore(f_new[q_opp], f_parts, f_eq_parts, Real(-1));
                }
            }

        private: 
            const Real omega_plus_;
            const Real omega_minus_;
            const Real one_minus_half_omega_plus_;
            const Real one_minus_half_omega_minus_;

            inline static constexpr Real magic_number_ = Real(3) / Real(16);

            constexpr void runCore(
                Real& f_new,
                detail::SymAsymParts f_parts,
                detail::SymAsymParts f_eq_parts,
                Real asym_sign
            ) const noexcept {
                using detail::relax;
                f_new = relax(f_parts.sym, f_eq_parts.sym, omega_plus_) + asym_sign * relax(f_parts.asym, f_eq_parts.asym, omega_minus_);
            }

            [[nodiscard]] static Real computeOmegaMinus(Real omega_plus) noexcept {
                constexpr Real one      = Real(1);
                constexpr Real one_half = Real(0.5);
                const Real tau_plus  = one / omega_plus;
                const Real tau_minus = (magic_number_ / (tau_plus - one_half)) + one_half;
                return one / tau_minus;
            }
    };
    
} // namespace lbm::collision