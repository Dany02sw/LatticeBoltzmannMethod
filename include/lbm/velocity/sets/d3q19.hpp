#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>


namespace lbm::velocity{

    using D3Q19 = detail::SetDescriptor<
        3, 19,
        std::array{
            detail::GeneratorKind::E1,
            detail::GeneratorKind::E2,
            detail::GeneratorKind::E3,
            detail::GeneratorKind::E1PlusE2,
            detail::GeneratorKind::E1MinusE2,
            detail::GeneratorKind::E2PlusE3,
            detail::GeneratorKind::E2MinusE3
        },
        detail::LatticeWeights{
            .rest      = Real(1) / 3,
            .cartesian = Real(1) / 18,
            .edge      = Real(1) / 36
        }
    >;

} // namespace lbm::velocity
