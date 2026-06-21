"""
visualize.py — LBM solver debug visualization (1D / 2D / 3D).

Infers dimensionality from CSV columns:
    1D : x, rho, ux
    2D : x, y, rho, ux, uy
    3D : x, y, z, rho, ux, uy, uz

Usage:
    python visualize.py <output.csv> [options]

Options:
    --step N      label the figure with simulation step N
    --slice-z N   z-slice index for 3D plots (default: nz // 2)
    --save        save figure to PNG instead of showing interactively
    --vtk         export to VTK (.vts) for ParaView — 3D only, requires pyevtk
"""

import argparse
import sys
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path


# ---------------------------------------------------------------------------
# Loading
# ---------------------------------------------------------------------------

def infer_dim(df: pd.DataFrame) -> int:
    """Infer spatial dimension from CSV column names."""
    if "z" in df.columns:
        return 3
    if "y" in df.columns:
        return 2
    return 1


def load(path: str) -> dict:
    """
    Load a solver CSV and return a dict with dimension, grid sizes,
    and velocity/density fields as 3D numpy arrays shaped (nx, ny, nz).
    1D and 2D fields use ny=1 and nz=1 as degenerate dimensions.
    """
    df = pd.read_csv(path)
    dim = infer_dim(df)

    required = {"x", "rho", "ux"}
    if dim >= 2:
        required |= {"y", "uy"}
    if dim == 3:
        required |= {"z", "uz"}

    missing = required - set(df.columns)
    if missing:
        raise ValueError(f"CSV missing columns: {missing}")

    nx = df["x"].max() + 1
    ny = df["y"].max() + 1 if dim >= 2 else 1
    nz = df["z"].max() + 1 if dim == 3  else 1

    shape = (nx, ny, nz)
    rho = np.zeros(shape)
    ux  = np.zeros(shape)
    uy  = np.zeros(shape) if dim >= 2 else None
    uz  = np.zeros(shape) if dim == 3  else None

    for _, row in df.iterrows():
        xi = int(row["x"])
        yi = int(row["y"]) if dim >= 2 else 0
        zi = int(row["z"]) if dim == 3  else 0
        rho[xi, yi, zi] = row["rho"]
        ux[xi, yi, zi]  = row["ux"]
        if dim >= 2:
            uy[xi, yi, zi] = row["uy"]
        if dim == 3:
            uz[xi, yi, zi] = row["uz"]

    umag = np.sqrt(
        ux**2
        + (uy**2 if uy is not None else 0)
        + (uz**2 if uz is not None else 0)
    )

    return dict(dim=dim, nx=nx, ny=ny, nz=nz,
                rho=rho, ux=ux, uy=uy, uz=uz, umag=umag)


# ---------------------------------------------------------------------------
# Shared style helpers
# ---------------------------------------------------------------------------

_DARK_BG  = "#0d1520"
_PANEL_BG = "#111d2c"
_BORDER   = "#1e3048"
_TICK_COL = "#7aaac8"
_TITLE_COL = "#4fc3f7"
_TEXT_COL  = "#c9d8e8"


def _style_ax(ax):
    ax.set_facecolor(_PANEL_BG)
    for spine in ax.spines.values():
        spine.set_edgecolor(_BORDER)
    ax.tick_params(colors=_TICK_COL, labelsize=8)


def _colorbar(fig, im, ax, label):
    cb = fig.colorbar(im, ax=ax, fraction=0.046, pad=0.04)
    cb.ax.tick_params(colors=_TICK_COL, labelsize=7)
    cb.set_label(label, color=_TICK_COL, fontsize=8)


def _panel_title(ax, text):
    ax.set_title(text, color=_TITLE_COL, fontsize=9, fontfamily="monospace", pad=6)


def _fig_title(fig, src, step, dim, slice_z=None):
    t = f"LBM debug [{dim}D] — {Path(src).name}"
    if step is not None:
        t += f" — step {step}"
    if slice_z is not None:
        t += f" — z={slice_z}"
    fig.suptitle(t, color=_TEXT_COL, fontsize=11, fontfamily="monospace", y=0.98)


def _save_or_show(fig, save: bool, src: str):
    if save:
        out = Path(src).with_suffix(".png")
        fig.savefig(out, dpi=150, bbox_inches="tight", facecolor=fig.get_facecolor())
        print(f"saved → {out}")
    else:
        plt.show()


# ---------------------------------------------------------------------------
# Plotting
# ---------------------------------------------------------------------------

def plot_1d(data: dict, step, save, src):
    """Plot density and x-velocity profiles for a 1D simulation."""
    rho = data["rho"][:, 0, 0]
    ux  = data["ux"][:, 0, 0]
    xs  = np.arange(data["nx"])

    fig, axes = plt.subplots(1, 2, figsize=(10, 4))
    fig.patch.set_facecolor(_DARK_BG)
    _fig_title(fig, src, step, 1)

    for ax, field, label, color in zip(
        axes,
        [rho, ux],
        ["ρ(x)", "uₓ(x)"],
        ["#f48fb1", "#4fc3f7"],
    ):
        _style_ax(ax)
        ax.plot(xs, field, color=color, linewidth=1.5)
        ax.axhline(0, color=_BORDER, linewidth=0.8, linestyle="--")
        _panel_title(ax, label)

    plt.tight_layout(rect=[0, 0, 1, 0.95])
    _save_or_show(fig, save, src)


def plot_2d(data: dict, step, save, src):
    """Plot density, velocity components, speed, and streamlines for a 2D simulation."""
    nx, ny   = data["nx"], data["ny"]
    rho      = data["rho"][:, :, 0]
    ux       = data["ux"][:, :, 0]
    uy       = data["uy"][:, :, 0]
    umag     = data["umag"][:, :, 0]
    extent   = [0, nx, 0, ny]

    fig, axes = plt.subplots(2, 2, figsize=(11, 9))
    fig.patch.set_facecolor(_DARK_BG)
    for ax in axes.flat:
        _style_ax(ax)
    _fig_title(fig, src, step, 2)

    im = axes[0, 0].imshow(rho.T, origin="lower", extent=extent,
                            cmap="plasma", aspect="auto")
    _colorbar(fig, im, axes[0, 0], "ρ")
    _panel_title(axes[0, 0], "density  ρ(x,y)")

    for ax, field, label in [
        (axes[0, 1], ux,   "uₓ(x,y)"),
        (axes[1, 0], uy,   "u_y(x,y)"),
    ]:
        vlim = np.abs(field).max() or 1.0
        im = ax.imshow(field.T, origin="lower", extent=extent,
                       cmap="RdBu_r", vmin=-vlim, vmax=vlim, aspect="auto")
        _colorbar(fig, im, ax, label.split("(")[0].strip())
        _panel_title(ax, label)

    im = axes[1, 1].imshow(umag.T, origin="lower", extent=extent,
                            cmap="inferno", aspect="auto")
    _colorbar(fig, im, axes[1, 1], "|u|")
    _panel_title(axes[1, 1], "speed |u| + streamlines")

    xs = np.linspace(0.5, nx - 0.5, nx)
    ys = np.linspace(0.5, ny - 0.5, ny)
    try:
        axes[1, 1].streamplot(xs, ys, ux.T, uy.T,
                              color="#4fc3f755", linewidth=0.6,
                              density=1.2, arrowsize=0.8)
    except Exception:
        pass

    plt.tight_layout(rect=[0, 0, 1, 0.96])
    _save_or_show(fig, save, src)


def plot_3d(data: dict, step, save, src, slice_z: int):
    """
    Plot a z-slice of density, velocity components, and streamlines
    for a 3D simulation. slice_z selects which z index to display.
    """
    nx, ny = data["nx"], data["ny"]
    z      = slice_z
    rho    = data["rho"][:, :, z]
    ux     = data["ux"][:, :, z]
    uy     = data["uy"][:, :, z]
    uz     = data["uz"][:, :, z]
    umag   = data["umag"][:, :, z]
    extent = [0, nx, 0, ny]

    fig, axes = plt.subplots(2, 3, figsize=(15, 9))
    fig.patch.set_facecolor(_DARK_BG)
    for ax in axes.flat:
        _style_ax(ax)
    _fig_title(fig, src, step, 3, slice_z=z)

    im = axes[0, 0].imshow(rho.T, origin="lower", extent=extent,
                            cmap="plasma", aspect="auto")
    _colorbar(fig, im, axes[0, 0], "ρ")
    _panel_title(axes[0, 0], "density  ρ")

    for ax, field, label in [
        (axes[0, 1], ux,   "uₓ"),
        (axes[0, 2], uy,   "u_y"),
        (axes[1, 0], uz,   "u_z"),
        (axes[1, 1], umag, "|u|"),
    ]:
        if label == "|u|":
            im = ax.imshow(field.T, origin="lower", extent=extent,
                           cmap="inferno", aspect="auto")
        else:
            vlim = np.abs(field).max() or 1.0
            im = ax.imshow(field.T, origin="lower", extent=extent,
                           cmap="RdBu_r", vmin=-vlim, vmax=vlim, aspect="auto")
        _colorbar(fig, im, ax, label)
        _panel_title(ax, f"{label}(x,y,z={z})")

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
    _save_or_show(fig, save, src)


# ---------------------------------------------------------------------------
# VTK export
# ---------------------------------------------------------------------------

def export_vtk(data: dict, src: str):
    """
    Export all 3D fields to a VTK structured grid file (.vts) for ParaView.
    Requires pyevtk: pip install pyevtk
    """
    try:
        from pyevtk.hl import gridToVTK
    except ImportError:
        print("error: pyevtk not found — pip install pyevtk", file=sys.stderr)
        sys.exit(1)

    nx, ny, nz = data["nx"], data["ny"], data["nz"]
    xs = np.arange(nx + 1, dtype=np.float64)
    ys = np.arange(ny + 1, dtype=np.float64)
    zs = np.arange(nz + 1, dtype=np.float64)

    def _c(a): return np.ascontiguousarray(a, dtype=np.float64)

    out = str(Path(src).with_suffix(""))
    gridToVTK(
        out, xs, ys, zs,
        cellData={
            "rho":  (_c(data["rho"]),),
            "ux":   (_c(data["ux"]),),
            "uy":   (_c(data["uy"]),),
            "uz":   (_c(data["uz"]),),
            "umag": (_c(data["umag"]),),
        },
    )
    print(f"saved → {out}.vts")


# ---------------------------------------------------------------------------
# Entry point
# ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument("csv",       help="path to solver CSV output")
    parser.add_argument("--step",    type=int, default=None)
    parser.add_argument("--slice-z", type=int, default=None, dest="slice_z")
    parser.add_argument("--save",    action="store_true")
    parser.add_argument("--vtk",     action="store_true")
    args = parser.parse_args()

    try:
        data = load(args.csv)
    except (FileNotFoundError, ValueError) as e:
        print(f"error: {e}", file=sys.stderr)
        sys.exit(1)

    dim = data["dim"]
    print(f"grid {data['nx']}×{data['ny']}×{data['nz']} [{dim}D] | "
          f"ρ ∈ [{data['rho'].min():.4f}, {data['rho'].max():.4f}] | "
          f"|u|_max = {data['umag'].max():.4f}")

    if args.vtk:
        if dim != 3:
            print("error: --vtk is only available for 3D output", file=sys.stderr)
            sys.exit(1)
        export_vtk(data, args.csv)
        return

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


if __name__ == "__main__":
    main()
