#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>

namespace lbm::velocity{

    using D1Q3 = detail::SetDescriptor<
        1, 3,
        std::array<detail::GeneratorKind, detail::pair_counts<3>>{
            detail::GeneratorKind::E1
        },
        detail::LatticeWeights{
            .rest      = Real(2) / 3,
            .cartesian = Real(1) / 6 
        }
    >;

} // namespace lbm::velocity
