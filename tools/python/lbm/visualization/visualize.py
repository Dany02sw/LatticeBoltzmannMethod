#!/usr/bin/env python3
"""Plot LBM solver debug output (1D / 2D / 3D).

For VTK export, use export_vtk.py instead.

CLI usage (after `pip install -e .` from the repo root):
    lbm plot <output.csv> [options]

Options:
    --step N      label the figure with simulation step N
    --slice-z N   z-slice index for 3D plots (default: nz // 2)
    --save        save figure to PNG instead of showing interactively
"""

import sys

import numpy as np
import matplotlib.pyplot as plt

from .._cli_common import command_parser

from ._io import load
from ._style import style_ax, colorbar, panel_title, fig_title, save_or_show, DARK_BG, BORDER


def plot_1d(data: dict, step, save, src):
    """Plot density and x-velocity profiles for a 1D simulation."""
    rho = data["rho"][:, 0, 0]
    ux = data["ux"][:, 0, 0]
    xs = np.arange(data["nx"])

    fig, axes = plt.subplots(1, 2, figsize=(10, 4))
    fig.patch.set_facecolor(DARK_BG)
    fig_title(fig, src, step, 1)

    for ax, field, label, color in zip(
        axes,
        [rho, ux],
        ["ρ(x)", "uₓ(x)"],
        ["#f48fb1", "#4fc3f7"],
    ):
        style_ax(ax)
        ax.plot(xs, field, color=color, linewidth=1.5)
        ax.axhline(0, color=BORDER, linewidth=0.8, linestyle="--")
        panel_title(ax, label)

    plt.tight_layout(rect=[0, 0, 1, 0.95])
    save_or_show(fig, save, src)


def plot_2d(data: dict, step, save, src):
    """Plot density, velocity components, speed, and streamlines for a 2D simulation."""
    nx, ny = data["nx"], data["ny"]
    rho = data["rho"][:, :, 0]
    ux = data["ux"][:, :, 0]
    uy = data["uy"][:, :, 0]
    umag = data["umag"][:, :, 0]
    extent = [0, nx, 0, ny]

    fig, axes = plt.subplots(2, 2, figsize=(11, 9))
    fig.patch.set_facecolor(DARK_BG)
    for ax in axes.flat:
        style_ax(ax)
    fig_title(fig, src, step, 2)

    im = axes[0, 0].imshow(rho.T, origin="lower", extent=extent,
                            cmap="plasma", aspect="auto")
    colorbar(fig, im, axes[0, 0], "ρ")
    panel_title(axes[0, 0], "density  ρ(x,y)")

    for ax, field, label in [
        (axes[0, 1], ux, "uₓ(x,y)"),
        (axes[1, 0], uy, "u_y(x,y)"),
    ]:
        vlim = np.abs(field).max() or 1.0
        im = ax.imshow(field.T, origin="lower", extent=extent,
                        cmap="RdBu_r", vmin=-vlim, vmax=vlim, aspect="auto")
        colorbar(fig, im, ax, label.split("(")[0].strip())
        panel_title(ax, label)

    im = axes[1, 1].imshow(umag.T, origin="lower", extent=extent,
                            cmap="inferno", aspect="auto")
    colorbar(fig, im, axes[1, 1], "|u|")
    panel_title(axes[1, 1], "speed |u| + streamlines")

    xs = np.linspace(0.5, nx - 0.5, nx)
    ys = np.linspace(0.5, ny - 0.5, ny)
    try:
        axes[1, 1].streamplot(xs, ys, ux.T, uy.T,
                               color="#4fc3f755", linewidth=0.6,
                               density=1.2, arrowsize=0.8)
    except Exception:
        pass

    plt.tight_layout(rect=[0, 0, 1, 0.96])
    save_or_show(fig, save, src)


def plot_3d(data: dict, step, save, src, slice_z: int):
    """
    Plot a z-slice of density, velocity components, and streamlines
    for a 3D simulation. slice_z selects which z index to display.
    """
    nx, ny = data["nx"], data["ny"]
    z = slice_z
    rho = data["rho"][:, :, z]
    ux = data["ux"][:, :, z]
    uy = data["uy"][:, :, z]
    uz = data["uz"][:, :, z]
    umag = data["umag"][:, :, z]
    extent = [0, nx, 0, ny]

    fig, axes = plt.subplots(2, 3, figsize=(15, 9))
    fig.patch.set_facecolor(DARK_BG)
    for ax in axes.flat:
        style_ax(ax)
    fig_title(fig, src, step, 3, slice_z=z)

    im = axes[0, 0].imshow(rho.T, origin="lower", extent=extent,
                            cmap="plasma", aspect="auto")
    colorbar(fig, im, axes[0, 0], "ρ")
    panel_title(axes[0, 0], "density  ρ")

    for ax, field, label in [
        (axes[0, 1], ux, "uₓ"),
        (axes[0, 2], uy, "u_y"),
        (axes[1, 0], uz, "u_z"),
        (axes[1, 1], umag, "|u|"),
    ]:
        if label == "|u|":
            im = ax.imshow(field.T, origin="lower", extent=extent,
                            cmap="inferno", aspect="auto")
        else:
            vlim = np.abs(field).max() or 1.0
            im = ax.imshow(field.T, origin="lower", extent=extent,
                            cmap="RdBu_r", vmin=-vlim, vmax=vlim, aspect="auto")
        colorbar(fig, im, ax, label)
        panel_title(ax, f"{label}(x,y,z={z})")

    xs = np.linspace(0.5, nx - 0.5, nx)
    ys = np.linspace(0.5, ny - 0.5, ny)
    try:
        axes[1, 1].streamplot(xs, ys, ux.T, uy.T,
                               color="#4fc3f755", linewidth=0.6,
                               density=1.2, arrowsize=0.8)
    except Exception:
        pass

    axes[1, 2].axis("off")

    plt.tight_layout(rect=[0, 0, 1, 0.96])
    save_or_show(fig, save, src)


def main():
    run(_build_parser().parse_args())


def _build_parser(subparsers=None):
    parser = command_parser(subparsers, "plot", __doc__)
    parser.add_argument("csv", help="path to solver CSV output")
    parser.add_argument("--step", type=int, default=None)
    parser.add_argument("--slice-z", type=int, default=None, dest="slice_z")
    parser.add_argument("--save", action="store_true")
    return parser


def run(args):
    try:
        data = load(args.csv)
    except (FileNotFoundError, ValueError) as e:
        print(f"error: {e}", file=sys.stderr)
        sys.exit(1)

    dim = data["dim"]
    print(f"grid {data['nx']}×{data['ny']}×{data['nz']} [{dim}D] | "
          f"ρ ∈ [{data['rho'].min():.4f}, {data['rho'].max():.4f}] | "
          f"|u|_max = {data['umag'].max():.4f}")

    if dim == 1:
        plot_1d(data, args.step, args.save, args.csv)
    elif dim == 2:
        plot_2d(data, args.step, args.save, args.csv)
    else:
        slice_z = args.slice_z if args.slice_z is not None else data["nz"] // 2
        if not (0 <= slice_z < data["nz"]):
            print(f"error: --slice-z must be in [0, {data['nz'] - 1}]", file=sys.stderr)
            sys.exit(1)
        plot_3d(data, args.step, args.save, args.csv, slice_z)


def add_subparser(subparsers):
    """Register this command under the aggregated `lbm` parser."""
    _build_parser(subparsers).set_defaults(func=run)


if __name__ == "__main__":
    main()
