// Exercises gatherMacroStateFields end to end against the real MacroStateBuffer: fills it the way
// MonophaseSolver does (initialize/storeMacroState), then gathers + writes a frame.
#include <cstddef>
#include <iostream>

#include <lbm/types.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>
#include <lbm/postprocess/io/vtk_export.hpp>

#include <tbx/io/output/vtk_writer.hpp>

using namespace lbm;
using lbm::grid::CartesianLayout;
using lbm::grid::MacroStateBuffer;

constexpr Dim D = 3;
constexpr std::size_t nx = 5, ny = 4, nz = 3;

int main() {
    CartesianLayout<D> layout{Coords<D>{Coord(nx), Coord(ny), Coord(nz)}};
    MacroStateBuffer<D> macro{layout.gridVolume()};

    for (Coord x = 0; x < Coord(nx); ++x)
        for (Coord y = 0; y < Coord(ny); ++y)
            for (Coord z = 0; z < Coord(nz); ++z) {
                const Coords<D> c{x, y, z};
                const Index idx = layout.nodeIndex(c);
                macro.initialize(idx, Real(1) + Real(x) * Real(0.01), Field<D>{Real(x), Real(y), Real(z)});
            }

    GridBuffer<Real>     rho_scratch;
    GridBuffer<Field<D>> vel_scratch;
    const auto fields = lbm::postprocess::gatherMacroStateFields<D>(layout, macro, rho_scratch, vel_scratch);

    if (fields.size() != 2) { std::cerr << "FAIL: expected 2 fields, got " << fields.size() << "\n"; return 1; }
    if (fields[0].name != "density" || fields[1].name != "velocity") {
        std::cerr << "FAIL: unexpected field names\n";
        return 1;
    }

    const auto points = lbm::postprocess::vtkPoints<D>(layout);
    tbx::io::VTKWriter<D, Real> writer{points, lbm::postprocess::uniformSpacing<D>()};
    writer.write("macro_state_check.vti", fields);

    std::cout << "OK: gatherMacroStateFields wrote density+velocity from a real MacroStateBuffer.\n";
    return 0;
}