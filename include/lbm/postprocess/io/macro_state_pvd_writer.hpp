#pragma once

#include <filesystem>
#include <string_view>
#include <string>
#include <utility>
#include <cstddef>

#include <tbx/io/output/pvd_writer.hpp>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>
#include <lbm/postprocess/io/vtk_export.hpp>


namespace lbm::postprocess {

    template <Dim D, grid::Layout<D> L>
    class MacroStatePvdWriter {
        public:
            explicit MacroStatePvdWriter(
                std::filesystem::path directory, std::string_view case_name,
                L layout, Real dx = Real(1)
            ) :
                layout_{std::move(layout)},
                writer_{
                    std::move(directory), std::string(case_name),
                    vtkPoints<D>(layout_), uniformSpacing<D>(dx)
                } {}

            void writeFrame(Iteration time, const grid::MacroStateBuffer<D>& macro) {
                const auto fields = gatherMacroStateFields(layout_, macro, rho_scratch_, vel_scratch_);
                writer_.writeFrame(step_, time, fields);
                ++step_;
            }

        private:
            L                     layout_;
            tbx::io::PVDWriter<D> writer_;
            GridBuffer<Real>      rho_scratch_;
            GridBuffer<Field<D>>  vel_scratch_;
            std::size_t           step_ = 0;
    };


} // namespace lbm::postprocess