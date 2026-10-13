#pragma once

#include <utility>
#include <vector>

#include <lbm/types.hpp>

namespace lbm::grid::detail {

    class GridBuffer {
        public:
            [[nodiscard]] BufferSize size() const noexcept { return BufferSize(f_.size()); }

            void swapBuffers() noexcept { std::swap(f_, f_new_); }


        protected:
            explicit GridBuffer(BufferSize size) : f_(size, Real(0)), f_new_(size, Real(0)) {}

            std::vector<Real> f_, f_new_;
    };

} // namespace lbm::grid::detail