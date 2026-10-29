#pragma once

#include <lbm/types.hpp>
#include <tbx/exceptions/not_implemented.hpp>

namespace lbm::velocity::detail {

    consteval bool checkUnique() {
        tbx::except::NotImplemented{};
        return true;
    }

} // namespace lbm::velocity::detail