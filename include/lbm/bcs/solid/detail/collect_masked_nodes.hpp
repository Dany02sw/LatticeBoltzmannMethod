#pragma once

#include <lbm/types.hpp>
#include <lbm/bcs/detail/concepts.hpp>
#include <lbm/grid/utils/for_each_coord.hpp>


namespace lbm::bcs::detail {

    template <Dim D, detail::MaskPredicate<D> Predicate>
    [[nodiscard]] GridBuffer<Coords<D>> collectMaskedNodes(const Coords<D>& sizes, Predicate&& mask_predicate) {
        GridBuffer<Coords<D>> nodes;
        grid::forEachCoord(
            sizes,
            [&](const Coords<D>& coords) {
                if(mask_predicate(coords))
                    nodes.push_back(coords);
            }
        );
        return nodes;
    }

} // namespace lbm::bcs::detail