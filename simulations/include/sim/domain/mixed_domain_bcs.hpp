#pragma once

namespace sim::domain {

    template <typename StaticBCs, typename DynamicBCs>
    struct MixedDomainBCs {
        StaticBCs  static_bcs;
        DynamicBCs dynamic_bcs;
    };

} // namespace sim::domain