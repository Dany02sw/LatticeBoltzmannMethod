#pragma once

#include <filesystem>

#include <tbx/io/output/vtk_writer.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/domain/domain.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>
#include <lbm/postprocess/io/vtk_export.hpp>


namespace lbm::postprocess {

    template <Dim D, grid::Layout<D> L>
    class MacroStateVtkWriter {
        public:
            explicit MacroStateVtkWriter(L layout, Real dx = Real(1)) :
                layout_{std::move(layout)},
                writer_{vtkPoints<D>(layout_), uniformSpacing<D>(dx)} {}

            void write(const std::filesystem::path& path, const grid::MacroStateBuffer<D>& macro) {
                const auto fields = gatherMacroStateFields(layout_, macro, rho_scratch_, vel_scratch_);
                writer_.write(path, fields);
            }

        private:
            L                     layout_;
            tbx::io::VTKWriter<D> writer_;
            GridBuffer<Real>      rho_scratch_;
            GridBuffer<Field<D>>  vel_scratch_;
    };


    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, bcs::DynamicBC DynBCs>
    void writeMacroStateVtk(
        const std::filesystem::path& path, const domain::Domain<VS, L, DynBCs>& domain, Real dx = Real(1)
    ) {
        MacroStateVtkWriter<VS::D, L>{domain.layout(), dx}.write(path, domain.macroState());
    }

} // namespace lbm::postprocess