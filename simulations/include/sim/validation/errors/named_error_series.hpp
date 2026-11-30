#pragma once

#include <cstddef>
#include <string_view>

#include <lbm/postprocess/errors/error_series.hpp>

namespace sim::validation {

    template <std::size_t Nref>
    struct NamedErrorSeries {
        std::string_view name;
        lbm::postprocess::ErrorSeries<Nref> series;
    };

} // namespace sim::validation