#pragma once

#include <concepts>
#include <type_traits>

#include <lbm/types.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/detail/equilibrium_input.hpp>

namespace lbm::equilibrium {

    template <typename P>
    concept EquilibriumPolicy = requires(const P& p, detail::NodalInput common, detail::PopulationInput loop) {
        { p(common, loop) } -> std::same_as<Real>;
    };


    template <velocity::VelocitySet VS, EquilibriumPolicy Policy>
    class Equilibrium {
        public:
            template <typename... Args>
                requires (!std::same_as<std::remove_cvref_t<Args>, Equilibrium> && ...)
            explicit Equilibrium(Args&&... args) noexcept :
                policy_(std::forward<Args>(args)...) {}


            void compute(Real rho, const Field<VS::D>& u, Populations<VS::Q>& f_eq) const noexcept {
                const detail::NodalInput common{
                    .rho = rho,
                    .u2  = linalg::inner(u, u)
                };
                for(PopIndex q = 0; q < VS::Q; ++q){
                    const detail::PopulationInput loop {
                        .w   = VS::weights[q],
                        .cu  = linalg::inner(VS::directions[q], u),
                    };
                    f_eq[q] = policy_(common, loop);
                }
            }

        private:
            Policy policy_;
                  
    };

} // namespace lbm::equilibrium