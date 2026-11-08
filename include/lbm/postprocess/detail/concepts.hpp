#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits.hpp>


namespace lbm::postprocess::detail {

    template <NormKind NK>
    concept NormTraitsObj = requires (Real x, Real w) {
        { NormTraits<NK>::finalize(x, w) } -> std::convertible_to<Real>;
    };

} // namespace lbm::postprocess::detail