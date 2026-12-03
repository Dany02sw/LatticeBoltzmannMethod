#pragma once

#include <span>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/operators/detail/relax.hpp>
#include <lbm/collision/operators/detail/forcing_helpers.hpp>
#include <lbm/collision/operators/detail/collision_step_helpers.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>
#include <lbm/utils/compute_omega_from_viscosity.hpp>


namespace lbm::collision {

    enum class MagicNumber {
        StraightWall,
        BestStability,
        DiagonalWall,
        ScalarTransport,
        PorousMedia,
        AdvectionDominated
    };

    namespace detail {

        [[nodiscard]] consteval Real magicNumberValue(MagicNumber mn) noexcept {
            switch (mn) {
                case MagicNumber::StraightWall:       return Real(3) / Real(16);
                case MagicNumber::BestStability:      return Real(1) / Real (4);
                case MagicNumber::DiagonalWall:       return Real(3) / Real(8);
                case MagicNumber::ScalarTransport:    return Real(1) / Real(6);
                case MagicNumber::PorousMedia:        return Real(1) / Real(8);
                case MagicNumber::AdvectionDominated: return Real(1) / Real(12);
            }
        }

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


    template <velocity::VelocitySet VS, MagicNumber Lambda = MagicNumber::StraightWall>
    class TRT {
        public: 
            explicit TRT(Real omega_plus) noexcept :
                TRT{omega_plus, computeOmegaMinus(omega_plus)} {}

            explicit TRT(Real omega_plus, Real omega_minus) noexcept :
                omega_plus_{omega_plus},
                omega_minus_{omega_minus},
                one_minus_half_omega_plus_{detail::forcingWeight(omega_plus_)},
                one_minus_half_omega_minus_{detail::forcingWeight(omega_minus_)} {}

            [[nodiscard]] static TRT fromViscosity(Real nu) noexcept {
                return TRT{utils::computeOmegaFromViscosity<VS>(nu)};
            }

            [[nodiscard]] static TRT fromViscosity(Real nu, Real omega_minus) noexcept {
                return TRT{utils::computeOmegaFromViscosity<VS>(nu), omega_minus};
            }


            template <forcing::ForcingScheme<VS> Forcing, equilibrium::EquilibriumPolicy<VS::D> EqPolicy>
            void apply(
                std::span<Real, VS::Q> f_new,
                std::span<const Real, VS::Q> f,
                const moments::MacroState<VS::D>& ms,
                Real eq_aux,
                const Field<VS::D>& force,
                const EqPolicy& eq_policy
            ) const noexcept {
                f_new[0] = detail::relaxRestWithForcing<VS, Forcing>(
                        f[0], omega_plus_, one_minus_half_omega_plus_, force,
                        ms, eq_aux, eq_policy
                    );
                for (const PopIndex q : VS::generators_q) {
                    const PopIndex q_opp = VS::opp[q];

                    const auto [cu_over_cs2, f_eq] = detail::precomputeForCollision<VS>(ms, eq_aux, q, eq_policy);
                    const Real cu_over_cs2_opp     = - cu_over_cs2;
                    const Real f_eq_opp            = eq_policy.compute(ms.rho, eq_aux, cu_over_cs2_opp, q_opp);

                    const detail::SymAsymParts f_parts    = detail::computeSymAndAsymParts(f[q], f[q_opp]);
                    const detail::SymAsymParts f_eq_parts = detail::computeSymAndAsymParts(f_eq, f_eq_opp);

                    Real sym_term  = detail::relaxTerm(f_parts.sym,  f_eq_parts.sym,  omega_plus_);
                    Real asym_term = detail::relaxTerm(f_parts.asym, f_eq_parts.asym, omega_minus_);

                    if constexpr (forcing::is_active_forcing_scheme_v<Forcing>) {
                        const Real src     = Forcing::computeSourceTerm(ms.u, cu_over_cs2,     q,     force);
                        const Real src_opp = Forcing::computeSourceTerm(ms.u, cu_over_cs2_opp, q_opp, force);
                        const detail::SymAsymParts src_parts = detail::computeSymAndAsymParts(src, src_opp);
                        sym_term  -= detail::forcingContribution(one_minus_half_omega_plus_,  src_parts.sym);
                        asym_term -= detail::forcingContribution(one_minus_half_omega_minus_, src_parts.asym);
                    }

                    f_new[q]     = f[q]     - (sym_term + asym_term);
                    f_new[q_opp] = f[q_opp] - (sym_term - asym_term);
                }
            }


        private: 
            const Real omega_plus_;
            const Real omega_minus_;
            const Real one_minus_half_omega_plus_;
            const Real one_minus_half_omega_minus_;

            inline static constexpr Real magic_number_ = detail::magicNumberValue(Lambda);

            [[nodiscard]] static Real computeOmegaMinus(Real omega_plus) noexcept {
                constexpr Real one      = Real(1);
                constexpr Real one_half = Real(0.5);
                const Real tau_plus  = one / omega_plus;
                const Real tau_minus = (magic_number_ / (tau_plus - one_half)) + one_half;
                return one / tau_minus;
            }
    };
    
} // namespace lbm::collision