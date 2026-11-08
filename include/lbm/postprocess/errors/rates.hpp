#pragma once

#include <cstddef>
#include <tbx/analysis/convergence_rates.hpp>
#include <lbm/types.hpp>


namespace lbm::postprocess {

    namespace detail {
    
        template <std::size_t Nref>
        using RateValues = decltype(
            tbx::analysis::convergenceRate(std::array<Real, Nref>{}, std::array<Real, Nref>{})
        );
    
    } // namespace detail

    template <std::size_t Nref>
    struct Rates {
        detail::RateValues<Nref> l1;
        detail::RateValues<Nref> l2;
        detail::RateValues<Nref> linf;
    };

} // namespace lbm::postprocess