#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::utils {

    template <Dim D, std::size_t AxisIdx, typename T>
    [[nodiscard]] auto constantDirectionVectorField(T constant) noexcept {
        static_assert(AxisIdx < D, "Index out of range!");
        return [constant] (const PhysCoords<D>&) {
            Field<D> res{};
            res[AxisIdx] = constant;
            return res;
        };
    }

} // namespace lbm::utils