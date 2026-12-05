#pragma once

#include <lbm/types.hpp>
#include <sim/domain/utils/hypersphere_mask.hpp>

namespace sim::domain::utils {

    template <lbm::Dim D, lbm::DimIndex FlowAxis>
        requires (D == 3)
    using Cylinder = Hypersphere<D, FlowAxis>;

} // namespace sim::domain::utils