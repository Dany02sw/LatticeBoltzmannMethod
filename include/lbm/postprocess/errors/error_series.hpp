#pragma once

#include <limits>
#include <cstddef>
#include <cassert>
#include <array>

#include <tbx/analysis/convergence_rates.hpp>

#include <lbm/types.hpp>
#include <lbm/postprocess/errors/rates.hpp>
#include <lbm/postprocess/errors/errors.hpp>


namespace lbm::postprocess {

    template <std::size_t Nref>
    class ErrorSeries {
        public:
            ErrorSeries() noexcept {
                l1_.fill(std::numeric_limits<Real>::quiet_NaN());
                l2_.fill(std::numeric_limits<Real>::quiet_NaN());
                linf_.fill(std::numeric_limits<Real>::quiet_NaN());
                x_refs_.fill(std::numeric_limits<Real>::quiet_NaN());
            }

            void record(std::size_t ref_idx, Errors errors, Real x_ref) noexcept {
                assert(ref_idx < Nref && "Index out of bounds!");
                l1_[ref_idx]     = errors.l1;
                l2_[ref_idx]     = errors.l2;
                linf_[ref_idx]   = errors.linf;
                x_refs_[ref_idx] = x_ref;
            }
            
            [[nodiscard]] Rates<Nref> computeRates() const {
                return {
                    .l1     = tbx::analysis::convergenceRate(l1_, x_refs_),
                    .l2     = tbx::analysis::convergenceRate(l2_, x_refs_),
                    .linf   = tbx::analysis::convergenceRate(linf_, x_refs_),
                    .x_refs = x_refs_
                };
            }

            [[nodiscard]] const std::array<Real, Nref>& l1()    const noexcept { return l1_;     }
            [[nodiscard]] const std::array<Real, Nref>& l2()    const noexcept { return l2_;     }
            [[nodiscard]] const std::array<Real, Nref>& lInf()  const noexcept { return linf_;   }
            [[nodiscard]] const std::array<Real, Nref>& xRefs() const noexcept { return x_refs_; }

        private:
            std::array<Real, Nref> l1_;
            std::array<Real, Nref> l2_;
            std::array<Real, Nref> linf_;
            std::array<Real, Nref> x_refs_;

    };


} // namespace lbm::postprocess