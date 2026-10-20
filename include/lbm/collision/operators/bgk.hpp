#pragma once

#include <span>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/operators/detail/relax.hpp>
#include <lbm/utils/compute_omega_from_viscosity.hpp>

namespace lbm::collision {

    template <velocity::VelocitySet VS>
    class BGKOperator {
        public: 
            explicit BGKOperator(Real omega) noexcept : omega_{omega} {}

            [[nodiscard]] static BGKOperator fromViscosity(Real nu) noexcept {
                return BGKOperator{utils::computeOmegaFromViscosity<VS>(nu)};
            }

            void apply(
                std::span<Real, VS::Q> f_new,
                std::span<const Real, VS::Q> f,
                const Populations<VS::Q>& f_eq
            ) const noexcept {
                for (PopIndex q = 0; q < VS::Q; ++q)
                    f_new[q] = detail::relax(f[q], f_eq[q], omega_);
            }

        private: 
            const Real omega_;
    };
    
} // namespace lbm::collision