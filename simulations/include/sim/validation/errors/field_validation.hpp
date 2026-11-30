#pragma once

#include <string_view>

#include <lbm/types.hpp>

namespace sim::validation {

    template <typename T, typename ExactFn>
    struct FieldValidation{
        const lbm::GridBuffer<T>& computed;
        ExactFn exact_fn;
        std::string_view name;
    };

} // namespace sim::validation