#pragma once

#include <span>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/linalg/operators/elementwise/product_in_place.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/linalg/c_scale.hpp>
#include <lbm/velocity/linalg/detail/accumulate_component.hpp>

namespace lbm::moments {

    namespace detail {
    
        template <velocity::VelocitySet VS, PopIndex Qq, Dim... Ds>
        constexpr void accumulateMomentsForQ(
            Real& rho, Field<VS::D>& u, Real f_q, std::index_sequence<Ds...>
        ) noexcept {
            rho += f_q;
            (velocity::detail::accumulateComponent<VS, Qq, Ds>(u[Ds], f_q), ...);
        }


        template <velocity::VelocitySet VS, PopIndex... Qs>
        [[nodiscard]] constexpr MacroState<VS::D> computeMomentsImpl(
            std::span<const Real, VS::Q> f, std::index_sequence<Qs...>
        ) noexcept {
            using linalg::operator*=;
            
            Real rho = f[0] + f[1];
            Field<VS::D> u = velocity::cScale<VS, 1>(f[1]);
            (accumulateMomentsForQ<VS, Qs>(rho, u, f[Qs + 2], std::make_index_sequence<VS::D>{}), ...);

            Real one_over_rho = Real(1) / rho;
            u *= one_over_rho;
            return {
                .rho          = rho,
                .one_over_rho = one_over_rho,
                .u            = u
            };
        }
    
    } // namespace detail

    
    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr MacroState<VS::D> computeMoments(std::span<const Real, VS::Q> f) noexcept {
        return detail::computeMomentsImpl<VS>(f, std::make_index_sequence<VS::Q - 2>{});
    }

 
} // namespace lbm::moments