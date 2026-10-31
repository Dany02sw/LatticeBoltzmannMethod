#pragma once

#include <lbm/types.hpp>


namespace lbm::velocity::detail {

    struct LatticeWeights {
        public:
            Real rest      = sentinel;
            Real cartesian = sentinel;
            Real edge      = sentinel;
            Real corner    = sentinel;

        private:
            static constexpr Real sentinel = Real(-1); 
    };

} // namespace lbm::velocity::detail