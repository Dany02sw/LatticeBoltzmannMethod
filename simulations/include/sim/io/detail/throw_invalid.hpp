#pragma once

#include <stdexcept>
#include <string_view>
#include <string>

namespace sim::io::detail {

    [[noreturn]] inline void throwInvalid(std::string_view arg) {
        throw std::invalid_argument("Invalid " + std::string(arg));
    }

} // namespace sim::io::detail