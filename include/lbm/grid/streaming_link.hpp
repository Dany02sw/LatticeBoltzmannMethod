#pragma once

#include <lbm/grid/distr_indices.hpp>

namespace lbm::grid {

    struct StreamingLink {
        DistrIndices source;
        DistrIndices target;
    };

} // namespace lbm::grid