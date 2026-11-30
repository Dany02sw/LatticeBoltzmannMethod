#pragma once

#include <string_view>

#include <lbm/postprocess/errors/errors.hpp>

namespace sim::validation {

    struct NamedErrors {
        std::string_view name;
        lbm::postprocess::Errors errors;
    };

} // namespace sim::validation