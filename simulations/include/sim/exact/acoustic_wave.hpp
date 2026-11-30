#pragma once

#include <utility>
#include <cstddef>
#include <cassert>
#include <cmath>

#include <tbx/math/pow.hpp>
#include <lbm/types.hpp>
#include <sim/features/acoustic_wave.hpp>

namespace sim::exact {

    struct AcousticWaveExactPrecompute {
        lbm::Real exp_term;
        lbm::Real omega_t;
    };


    template <lbm::Dim D, std::size_t WaveAxis>
    class AcousticWaveExactSolution {
        public:
            explicit AcousticWaveExactSolution(
                lbm::Real nu, lbm::Real cs, lbm::Real rho_0, features::AcousticWaveParams wave_params
            ) noexcept :
                rho_0_{rho_0},
                wave_params_{wave_params},
                omega_{cs * wave_params_.k},
                damping_rate_{lbm::Real(0.5) * features::acousticDampingCoefficient<D>(nu) * tbx::math::pow<2>(wave_params_.k)},
                velocity_prefactor_{-wave_params_.delta_rho * cs / rho_0_} {}

            [[nodiscard]] AcousticWaveExactPrecompute precompute(lbm::Iteration it) const noexcept {
                return {
                    .exp_term = std::exp(-damping_rate_* it),
                    .omega_t  = omega_ * it
                };
            }

            [[nodiscard]] lbm::Real rho(const lbm::Coords<D>& coords, AcousticWaveExactPrecompute p) const noexcept {
                return rho_0_ + wave_params_.delta_rho * p.exp_term * std::sin(kx(coords)) * std::cos(p.omega_t);
            }

            [[nodiscard]] lbm::Field<D> u(const lbm::Coords<D>& coords, AcousticWaveExactPrecompute p) const noexcept {
                lbm::Field<D> u{};
                u[WaveAxis] = velocity_prefactor_ * p.exp_term * std::cos(kx(coords)) * std::sin(p.omega_t);
                return u;
            }

            [[nodiscard]] auto wrapDensityExact(lbm::Iteration it) const noexcept {
                return wrapExact(
                    [this] (const lbm::Coords<D>& c, AcousticWaveExactPrecompute p) { return rho(c, p); },
                    it
                );
            }

            [[nodiscard]] auto wrapVelocityExact(lbm::Iteration it) const noexcept {
                return wrapExact(
                    [this] (const lbm::Coords<D>& c, AcousticWaveExactPrecompute p) { return u(c, p); },
                    it
                );
            }


        private:
            lbm::Real rho_0_;
            features::AcousticWaveParams wave_params_;
            lbm::Real omega_;
            lbm::Real damping_rate_;
            lbm::Real velocity_prefactor_;

            [[nodiscard]] constexpr lbm::Real kx(const lbm::Coords<D>& coords) const noexcept {
                return wave_params_.k * coords[WaveAxis];
            }

            template <std::invocable<const lbm::Coords<D>&, AcousticWaveExactPrecompute> Fn>
            [[nodiscard]] auto wrapExact(Fn&& fn, lbm::Iteration it) const noexcept {
                return [this, p = precompute(it), fn = std::forward<Fn>(fn)] (const lbm::Coords<D>& coords) {
                    return fn(coords, p);
                };
            }

    };

} // namespace sim::exact