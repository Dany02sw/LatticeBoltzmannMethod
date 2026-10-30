#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>

namespace lbm::velocity {

    using D3Q7 = detail::SetDescriptor<
        3, 7,
        std::array<detail::GeneratorKind, detail::pair_counts<7>>{
            detail::GeneratorKind::E1,
            detail::GeneratorKind::E2,
            detail::GeneratorKind::E3
        },
        detail::LatticeWeights{
            .rest      = Real(1) / 4,
            .cartesian = Real(1) / 8 
        }
    >;

} // namespace lbm::velocity