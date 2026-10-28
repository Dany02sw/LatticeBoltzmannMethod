#pragma once

#include <tuple>
#include <utility>

#include <lbm/types.hpp>

namespace lbm::bcs {

    template <Dim D, typename... Regions>
    class SolidRegions {
        public:
            explicit SolidRegions(Regions... regions) noexcept :
                regions_{std::move(regions)...} {}

            [[nodiscard]] GridBuffer<Coords<D>> nodes() const {
                GridBuffer<Coords<D>> solid_nodes;
                std::apply(
                    [&] (const auto&... r) { (append(solid_nodes, r), ...); },
                    regions_
                );
                return solid_nodes;
            }


        private:
            std::tuple<Regions...> regions_;

            template <typename Region>
                static void append(GridBuffer<Coords<D>>& solid_nodes, const Region& r) {
                    const GridBuffer<Coords<D>> nodes = r.nodes();
                    solid_nodes.insert(solid_nodes.end(), nodes.begin(), nodes.end());
                }
    };


    template <typename Head, typename... Rest>
    SolidRegions(Head, Rest...) -> SolidRegions<Head::D, Head, Rest...>;

} // namespace lbm::bcs