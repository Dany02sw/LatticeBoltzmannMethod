#!/usr/bin/env python3
"""Export LBM solver 3D debug output to a VTK rectilinear grid (.vtr) for ParaView.

3D output only. Requires pyevtk: pip install pyevtk (or `pip install -e .[vtk]`).

CLI usage (after `pip install -e .` from the repo root):
    lbm vtk-export <output.csv>
"""

import sys
from pathlib import Path

import numpy as np

from .._cli_common import command_parser
from ._io import load


def export_vtk(data: dict, src: str):
    """Export all 3D fields to a VTK rectilinear grid file (.vtr) for ParaView."""
    try:
        from pyevtk.hl import gridToVTK
    except ImportError:
        print("error: pyevtk not found — pip install pyevtk", file=sys.stderr)
        sys.exit(1)

    nx, ny, nz = data["nx"], data["ny"], data["nz"]
    xs = np.arange(nx + 1, dtype=np.float64)
    ys = np.arange(ny + 1, dtype=np.float64)
    zs = np.arange(nz + 1, dtype=np.float64)

    def _c(a):
        return np.ascontiguousarray(a, dtype=np.float64)

    out = str(Path(src).with_suffix(""))
    # 1D coordinate axes make this a rectilinear grid, so pyevtk writes .vtr (not .vts)
    written = gridToVTK(
        out, xs, ys, zs,
        cellData={
            "rho": _c(data["rho"]),
            "umag": _c(data["umag"]),
            # a 3-tuple is a genuine vector field: usable for glyphs/streamlines in ParaView
            "velocity": (_c(data["ux"]), _c(data["uy"]), _c(data["uz"])),
        },
    )
    print(f"saved → {written}")


def main():
    run(_build_parser().parse_args())


def _build_parser(subparsers=None):
    parser = command_parser(subparsers, "vtk-export", __doc__)
    parser.add_argument("csv", help="path to solver CSV output (3D only)")
    return parser


def run(args):
    try:
        data = load(args.csv)
    except (FileNotFoundError, ValueError) as e:
        print(f"error: {e}", file=sys.stderr)
        sys.exit(1)

    if data["dim"] != 3:
        print("error: VTK export is only available for 3D output", file=sys.stderr)
        sys.exit(1)

    export_vtk(data, args.csv)


def add_subparser(subparsers):
    """Register this command under the aggregated `lbm` parser."""
    _build_parser(subparsers).set_defaults(func=run)


if __name__ == "__main__":
    main()
