#pragma once

#include <span>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/operators/detail/relax.hpp>
#include <lbm/collision/operators/detail/forcing_helpers.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>
#include <lbm/utils/compute_omega_from_viscosity.hpp>

namespace lbm::collision {

    template <velocity::VelocitySet VS>
    class BGKOperator {
        public: 
            explicit BGKOperator(Real omega) noexcept :
                omega_{omega},
                one_minus_half_omega_{detail::forcingWeight(omega)} {}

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
                for (PopIndex q = 0; q < VS::Q; ++q)
                    f_new[q] = detail::relaxWithForcing<VS, Forcing>(
                        f[q], f_eq[q], omega_,
                        one_minus_half_omega_, u_at_idx, q, force_at_idx
                    );
            }

        private: 
            const Real omega_;
            const Real one_minus_half_omega_;
    };
    
} // namespace lbm::collision