#pragma once

#include <lbm/types.hpp>

namespace sim::validation {

    template <typename T, typename ExactFn>
    struct FieldValidation{
        const lbm::GridBuffer<T>& computed;
        ExactFn exact_fn;
    };

} // namespace sim::validation