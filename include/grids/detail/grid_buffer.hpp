#pragma once

#include <utility>
#include <vector>

#include <alias.hpp>

namespace lbm::grid::detail {

    class GridBuffer{
        protected:
            std::vector<Real> f_, f_new_;
            explicit GridBuffer(BufferSize size) : f_(size, Real(0)), f_new_(size, Real(0)) {}

        public:
            BufferSize size() const noexcept { return static_cast<BufferSize>(f_.size()); }

            void swapBuffers() noexcept { std::swap(f_, f_new_); }
    };

} // namespace lbm::grid::detail