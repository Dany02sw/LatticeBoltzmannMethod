#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>


namespace lbm::velocity {

    using D2Q5 = detail::SetDescriptor<
        2, 5,
        std::array<detail::GeneratorKind, detail::pair_counts<5>>{
            detail::GeneratorKind::E1,
            detail::GeneratorKind::E2
        },
        detail::LatticeWeights{
            .rest      = Real(1) / 3,
            .cartesian = Real(1) / 6 
        }
    >;

} // namespace lbm::velocity