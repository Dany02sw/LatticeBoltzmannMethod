#pragma once

#include <cstddef>
#include <string_view>

#include <tbx/analysis/convergence_rates.hpp>
#include <tbx/io/print.hpp>

#include <lbm/types.hpp>


namespace lbm::postprocess {

    namespace detail {
    
        template <std::size_t Nref>
        using RateValues = decltype(
            tbx::analysis::convergenceRate(std::array<Real, Nref>{}, std::array<Real, Nref>{})
        );
    
    } // namespace detail

    template <std::size_t Nref>
    class Rates {
        public:
            detail::RateValues<Nref> l1;
            detail::RateValues<Nref> l2;
            detail::RateValues<Nref> linf;
            std::array<Real, Nref>   x_refs;

            void print(std::string_view global_header) const {
                tbx::io::print("--- ", global_header, " ---");
            }

        private:
    };

} // namespace lbm::postprocess