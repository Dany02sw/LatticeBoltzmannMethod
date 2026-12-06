#pragma once

#include <concepts>
#include <ranges>
#include <lbm/types.hpp>

namespace lbm::grid {

    template <typename L, Dim D>
    concept Layout = requires(L& l, const Coords<D>& coords, Index idx) {
        { l.nodeIndex(coords) } -> std::same_as<Index>;
        { l.idxToCoords(idx)  } -> std::same_as<Coords<D>>;
        { l.sizes()           } -> std::same_as<const Coords<D>&>;
        { l.gridVolume()      } -> std::same_as<GridVolume>;
    };

    
    namespace detail {
    
        template <typename F, typename T, typename CoordsType>
        concept CallableOnCoords = requires(const F& f, const CoordsType& coords) {
            { f(coords) } -> std::same_as<T>;
        };
    
    } // namespace detail


    template <typename F, typename T, Dim D>
    concept GridField = detail::CallableOnCoords<F, T, Coords<D>>;

    template <typename F, Dim D>
    concept GridScalarField = GridField<F, Real, D>;

    template <typename F, Dim D>
    concept GridVectorField = GridField<F, Field<D>, D>;


    template <typename F, typename T, Dim D>
    concept GridPhysField = detail::CallableOnCoords<F, T, PhysCoords<D>>;

    template <typename F, Dim D>
    concept GridPhysScalarField = GridPhysField<F, Real, D>;

    template <typename F, Dim D>
    concept GridPhysVectorField = GridPhysField<F, Field<D>, D>;
    
    
    template <typename T>
    concept FluidInfoProvider = requires (const T& t) {
        t.macroState();
        t.topology().fluid_nodes;
    };

    template <typename R>
    concept IndexRange =
        std::ranges::forward_range<R> &&
        std::convertible_to<std::ranges::range_value_t<R>, Index>;

} // namespace lbm::grid