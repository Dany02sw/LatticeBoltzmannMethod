#pragma once

#include <span>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/moments/moments.hpp>
#include <lbm/moments/detail/to_index_sequence.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/linalg/c_scale.hpp>
#include <lbm/velocity/linalg/accumulate_component.hpp>


namespace lbm::moments {

    namespace detail {
    
        template <velocity::VelocitySet VS, PopIndex Qq, Dim... Ds>
        constexpr void accumulateMomentsForQ(
            Real& rho, Field<VS::D>& j, Real f_q, Real f_q_opp, std::index_sequence<Ds...>
        ) noexcept {
            rho += f_q + f_q_opp;
            const Real two_f_asym_q = f_q - f_q_opp;
            (velocity::accumulateComponent<VS, Qq, Ds>(j[Ds], two_f_asym_q), ...);
        }


        template <velocity::VelocitySet VS, PopIndex... Qs>
        constexpr void accumulateOver(
            Real& rho, Field<VS::D>& j, [[maybe_unused]] std::span<const Real, VS::Q> f, std::index_sequence<Qs...>
        ) noexcept {
            (accumulateMomentsForQ<VS, Qs>(rho, j, f[Qs], f[VS::opp[Qs]], std::make_index_sequence<VS::D>()), ...);
        }


        template <velocity::VelocitySet VS, PopIndex... Qs>
        [[nodiscard]] constexpr Moments<VS::D> computeMomentsImpl(
            std::span<const Real, VS::Q> f, std::index_sequence<Qs...>
        ) noexcept {
            Real rho = f[0];
            Field<VS::D> j;
            for (Dim d = 0; d < VS::D; ++d) {
                const PopIndex q     = VS::gens_split_qs.axis_q[d];
                const PopIndex q_opp = VS::opp[q];
                rho  += f[q] + f[q_opp];
                j[d]  = f[q] - f[q_opp];
            }
            accumulateOver<VS>(rho, j, f, detail::toIndexSequence<VS::gens_split_qs.others_q>());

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