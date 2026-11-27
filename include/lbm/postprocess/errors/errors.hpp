#pragma once

#include <limits>
#include <tbx/io/print.hpp>
#include <lbm/types.hpp>


namespace lbm::postprocess {

    struct Errors {
        Real l1   = std::numeric_limits<Real>::quiet_NaN();
        Real l2   = std::numeric_limits<Real>::quiet_NaN();
        Real linf = std::numeric_limits<Real>::quiet_NaN();

        void printErrors() const {
            tbx::io::print("||err||_L1   =",   l1);
            tbx::io::print("||err||_L2   =",   l2);
            tbx::io::print("||err||_LInf =", linf);
        }
    };

} // namespace lbm::postprocess