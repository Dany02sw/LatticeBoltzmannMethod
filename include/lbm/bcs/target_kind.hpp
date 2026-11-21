#pragma once

#include <concepts>

namespace lbm::bcs {

    enum class TargetKind { Local, Translating };

    template <typename Policy>
    concept HasTargetKind = requires {
        { Policy::target_kind_ } -> std::convertible_to<TargetKind>;
    };

} // namespace lbm::bcs