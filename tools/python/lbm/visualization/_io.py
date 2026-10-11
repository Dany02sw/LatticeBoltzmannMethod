"""Shared CSV loading for LBM solver debug output.

Infers dimensionality from CSV columns:
    1D : x, rho, ux
    2D : x, y, rho, ux, uy
    3D : x, y, z, rho, ux, uy, uz
"""

import numpy as np
import pandas as pd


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

    # x/y/z are grid indices but solvers often dump them as floats, so cast explicitly
    nx = int(df["x"].max()) + 1
    ny = int(df["y"].max()) + 1 if dim >= 2 else 1
    nz = int(df["z"].max()) + 1 if dim == 3 else 1

    shape = (nx, ny, nz)
    rho = np.zeros(shape)
    ux = np.zeros(shape)
    uy = np.zeros(shape) if dim >= 2 else None
    uz = np.zeros(shape) if dim == 3 else None

    for _, row in df.iterrows():
        xi = int(row["x"])
        yi = int(row["y"]) if dim >= 2 else 0
        zi = int(row["z"]) if dim == 3 else 0
        rho[xi, yi, zi] = row["rho"]
        ux[xi, yi, zi] = row["ux"]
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