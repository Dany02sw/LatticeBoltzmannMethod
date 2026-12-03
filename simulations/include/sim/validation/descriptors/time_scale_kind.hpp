#pragma once

namespace sim::validation {

    enum class TimeScaleKind { Diffusive, Wave };

    template <TimeScaleKind TS>
    struct TimeScaleKindProvider {
        static constexpr TimeScaleKind time_scale = TS; 
    };
    
} // namespace sim::validation