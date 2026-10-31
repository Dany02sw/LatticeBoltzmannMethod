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

    template <velocity::VelocitySet VS>
    class BGKOperator {
        public: 
            explicit BGKOperator(Real omega) noexcept :
                omega_{omega},
                one_minus_omega_half_{detail::forcingWeight(omega)} {}

            [[nodiscard]] static BGKOperator fromViscosity(Real nu) noexcept {
                return BGKOperator{utils::computeOmegaFromViscosity<VS>(nu)};
            }

            template <force::ForcingScheme<VS> Forcing>
            void apply(
                std::span<Real, VS::Q> f_new,
                std::span<const Real, VS::Q> f,
                const Populations<VS::Q>& f_eq,
                const Field<VS::D>& u_at_idx,
                const Field<VS::D>& force_at_idx
            ) const noexcept {
                for (PopIndex q = 0; q < VS::Q; ++q) {
                    f_new[q] = detail::relax(f[q], f_eq[q], omega_);
                    if constexpr (force::is_active_forcing_scheme_v<Forcing>) {
                        const Real src  = Forcing::computeSourceTerm(u_at_idx, q, force_at_idx);
                        f_new[q]       += one_minus_omega_half_ * src;
                    }
                }
            }

        private: 
            const Real omega_;
            const Real one_minus_omega_half_;
    };
    
} // namespace lbm::collision