#pragma once

#include <concepts>

namespace lbm::bcs {
    
    template <typename T>
    concept BCPolicy = requires(){};
} // namespace lbm::bcs