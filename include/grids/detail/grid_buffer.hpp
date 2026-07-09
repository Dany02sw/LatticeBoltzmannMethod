#pragma once

#include <vector>

namespace lbm::grid {

    class GridBuffer{
        protected:
            std::vector<double> f_, f_new_;
            explicit GridBuffer(int size) : f_(size, 0.0), f_new_(size, 0.0) {}

        public:
            int size() const { return static_cast<int>(f_.size()); }

            void swapBuffers() { std::swap(f_, f_new_); }
    };

} // namespace lbm::grid