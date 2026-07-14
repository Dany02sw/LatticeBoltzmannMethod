#pragma once

#include <vector>
#include <grids/validation.hpp>

namespace lbm::grid::detail {

    template <Grid1D G>
    std::vector<int> computeFluidNodes(const G& g) {
        std::vector<int> nodes;
        nodes.reserve(g.size());
        for (int x = 1; x < g.nx() - 1; ++x)
            nodes.push_back(g.nodeIndex({x}));
        return nodes;
    }

    template <Grid2D G>
    std::vector<int> computeFluidNodes(const G& g) {
        std::vector<int> nodes;
        nodes.reserve(g.size());
        for (int x = 1; x < g.nx() - 1; ++x)
            for (int y = 1; y < g.ny() - 1; ++y)
                nodes.push_back(g.nodeIndex({x, y}));
        return nodes;
    }

    template <Grid3D G>
    std::vector<int> computeFluidNodes(const G& g) {
        std::vector<int> nodes;
        nodes.reserve(g.size());
        for (int x = 1; x < g.nx() - 1; ++x)
            for (int y = 1; y < g.ny() - 1; ++y)
                for (int z = 1; z < g.nz() - 1; ++z)
                    nodes.push_back(g.nodeIndex({x, y, z}));
        return nodes;
    }

} // namespace lbm::grid::detail