#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/postprocess/norm_kind.hpp>
#include <lbm/grid/postprocess/norm_traits/norm_traits.hpp>


namespace lbm::grid::detail {

    template <NormKind NK>
    concept ReportableNorm = requires {
        NormTraits<NK>::name;
    };

    template <NormKind NK>
    concept NormTraitsObj = requires (Real x, Real w) {
        { NormTraits<NK>::finalize(x, w) } -> std::convertible_to<Real>;
    };

} // namespace lbm::grid::detail