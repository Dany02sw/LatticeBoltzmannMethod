#pragma once

#include <type_traits>

#include <lbm/types.hpp>

namespace lbm::grid {

    template <Dim D, typename F>
    void forEachCoord(const Coords<D>& sizes, F&& f)
        noexcept(std::is_nothrow_invocable_v<F&, const Coords<D>&>) {

        for (Dim d = 0; d < D; ++d)
            if (sizes[d] <= 0)
                return;

        Coords<D> coords{};
        while (true) {
            f(coords);

            Dim d = 0;
            while (d < D) {
                if (++coords[d] < sizes[d])
                    break;
                coords[d] = 0;
                ++d;
            }
            if (d == D)
                break;
        }
    }

} // namespace lbm::grid