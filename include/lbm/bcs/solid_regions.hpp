#pragma once

#include <tuple>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/bcs/detail/same_dim.hpp>

namespace lbm::bcs {

    template <Dim D_, typename... Regions>
    class SolidRegions {
        public:
            static constexpr Dim D = D_;

            explicit SolidRegions(Regions... regions) noexcept :
                regions_{std::move(regions)...} {
                    static_assert(
                        detail::sameDim<D, Regions...>(),
                        "All solid regions must share the same grid dimension!"
                    );
                }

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


    template <Dim D>
    using NoSolidRegions = SolidRegions<D>;

} // namespace lbm::bcs