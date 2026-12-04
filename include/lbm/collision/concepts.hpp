#pragma once

#include <concepts>
#include <span>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/moments/macro_state.hpp>


namespace lbm::collision {

    template <typename C, typename VS, typename F, typename E>
    concept CollisionalOperator =
        velocity::VelocitySet<VS>         &&
        forcing::ForcingScheme<F, VS>     &&
        equilibrium::EquilibriumPolicy<E> &&
        requires(
            C c,
            std::span<Real, VS::Q> f_new, std::span<const Real, VS::Q> f,
            const moments::MacroState<VS::D>& ms, Real u2_over_2cs2,
            const Field<VS::D>& force, const E& eq_policy
        ) {
            { c.template apply<F>(f_new, f, ms, u2_over_2cs2, force, eq_policy) } noexcept -> std::same_as<void>;
        };

    
    template <typename Coll>
    concept ConstructibleFromViscosity = requires (Real nu) {
        { Coll::fromViscosity(nu) } noexcept -> std::same_as<Coll>;
    };

} // namespace lbm::collision