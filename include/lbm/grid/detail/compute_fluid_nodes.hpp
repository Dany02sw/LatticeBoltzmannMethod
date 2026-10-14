#pragma once

#include <vector>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/detail/helpers/compute_inner_nodes.hpp>

namespace lbm::grid::detail {

    template <Grid1D G>
    [[nodiscard]] std::vector<Index> computeFluidNodes(const G& g) {
        std::vector<Index> nodes;
        nodes.reserve(computeInnerNodes(g));
        for (Coord x = 1; x < g.nx() - 1; ++x)
            nodes.push_back(g.nodeIndex({x}));
        return nodes;
    }

    template <Grid2D G>
    [[nodiscard]] std::vector<Index> computeFluidNodes(const G& g) {
        std::vector<Index> nodes;
        nodes.reserve(computeInnerNodes(g));
        for (Coord x = 1; x < g.nx() - 1; ++x)
            for (Coord y = 1; y < g.ny() - 1; ++y)
                nodes.push_back(g.nodeIndex({x, y}));
        return nodes;
    }

    template <Grid3D G>
    [[nodiscard]] std::vector<Index> computeFluidNodes(const G& g) {
        std::vector<Index> nodes;
        nodes.reserve(computeInnerNodes(g));
        for (Coord x = 1; x < g.nx() - 1; ++x)
            for (Coord y = 1; y < g.ny() - 1; ++y)
                for (Coord z = 1; z < g.nz() - 1; ++z)
                    nodes.push_back(g.nodeIndex({x, y, z}));
        return nodes;
    }


} // namespace lbm::grid::detail