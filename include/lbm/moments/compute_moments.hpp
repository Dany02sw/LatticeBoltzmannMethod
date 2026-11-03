#pragma once

#include <span>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/moments/moments.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/linalg/c_scale.hpp>
#include <lbm/velocity/linalg/accumulate_component.hpp>

namespace lbm::moments {

    namespace detail {
    
        template <velocity::VelocitySet VS, PopIndex Qq, Dim... Ds>
        constexpr void accumulateMomentsForQ(
            Real& rho, Field<VS::D>& j, Real f_q, std::index_sequence<Ds...>
        ) noexcept {
            rho += f_q;
            (velocity::accumulateComponent<VS, Qq, Ds>(j[Ds], f_q), ...);
        }


        template <velocity::VelocitySet VS, PopIndex... Qs>
        [[nodiscard]] constexpr Moments<VS::D> computeMomentsImpl(
            std::span<const Real, VS::Q> f, std::index_sequence<Qs...>
        ) noexcept {
            constexpr PopIndex last_q = VS::Q - 1;
            Real rho = f[0] + f[last_q];
            Field<VS::D> j = velocity::cScale<VS, last_q>(f[last_q]);
            (accumulateMomentsForQ<VS, Qs + 1>(rho, j, f[Qs + 1], std::make_index_sequence<VS::D>{}), ...);

            return {
                .rho = rho,
                .j   = j
            };
        }
    
    } // namespace detail

    
    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Moments<VS::D> computeMoments(std::span<const Real, VS::Q> f) noexcept {
        return detail::computeMomentsImpl<VS>(f, std::make_index_sequence<VS::Q - 2>{});
    }

 
} // namespace lbm::moments