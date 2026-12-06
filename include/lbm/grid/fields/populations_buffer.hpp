#pragma once

#include <utility>
#include <span>
#include <algorithm>
#include <limits>

#include <lbm/types.hpp>

namespace lbm::grid {
    
    template <LatticeSize Q>
    class PopulationsBuffer {
        public:
            explicit PopulationsBuffer(GridVolume grid_volume) :
                f_(grid_volume * Q, std::numeric_limits<Real>::quiet_NaN()),
                f_new_(f_) {}

            void initialize(Index node_idx, const Populations<Q>& f_eq_0) noexcept {
                std::ranges::copy(f_eq_0, f(node_idx).begin());
                std::ranges::copy(f_eq_0, f_new(node_idx).begin());
            }

            [[nodiscard]] Real  f(Index node_idx, PopIndex q) const noexcept { return f_[flatIndex(node_idx, q)]; }
            [[nodiscard]] Real& f(Index node_idx, PopIndex q)       noexcept { return f_[flatIndex(node_idx, q)]; }

            [[nodiscard]] std::span<const Real, Q> f(Index node_idx) const noexcept {
                return std::span<const Real, Q>(f_.data() + flatIndex(node_idx, PopIndex(0)), Q);
            }
            [[nodiscard]] std::span<Real, Q> f(Index node_idx) noexcept {
                return std::span<Real, Q>(f_.data() + flatIndex(node_idx, PopIndex(0)), Q);
            }
            [[nodiscard]] std::span<Real, Q> f_new(Index node_idx) noexcept {
                return std::span<Real, Q>(f_new_.data() + flatIndex(node_idx, PopIndex(0)), Q);
            } 

            [[nodiscard]] Real& f_new(Index node_idx, PopIndex q)   noexcept { return f_new_[flatIndex(node_idx, q)]; }

            void swapBuffers() noexcept { std::swap(f_, f_new_); }


        private:
            GridBuffer<Real>  f_;
            GridBuffer<Real>  f_new_;


            [[nodiscard]] static constexpr Index flatIndex(Index node_idx, PopIndex q) noexcept {
                return node_idx * Q + q;
            }
            
    };
    
} // namespace lbm::grid