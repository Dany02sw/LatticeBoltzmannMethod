"""
Reorder a lattice's literature MRT matrix to match the population ordering
actually used by the project's velocity-set header.

The matrices in mrt_matrices.py were derived against whatever direction
ordering their source uses; this project's own velocity sets are built
procedurally, by opposite pairs (see generator_algebra.py), which is a
different ordering. Rather than hand-editing the matrices, this module
derives the ordering they *were* written against straight from the matrix
itself -- the rows its comments mark as jx/jy/jz are, by construction of an
MRT moment matrix, exactly the raw velocity components for that ordering --
and permutes the matrix's columns to match the header's real ordering.
"""

import sympy as sp

from .mrt_matrices import LATTICES
from .velocity_header import load_velocity_set

# Row index of the raw cx / cy / cz component within each lattice's matrix,
# read off the "# jx" / "# jy" / "# jz" comments in mrt_matrices.py. A 2D
# lattice simply has no "cz" entry.
CANONICAL_VELOCITY_ROWS = {
    "d1q3":  {"cx": 1},
    "d2q5":  {"cx": 1, "cy": 2},
    "d2q9":  {"cx": 3, "cy": 5},
    "d3q7":  {"cx": 1, "cy": 2, "cz": 3},
    "d3q15": {"cx": 3, "cy": 5, "cz": 7},
    "d3q19": {"cx": 3, "cy": 5, "cz": 7},
    "d3q27": {"cx": 4, "cy": 5, "cz": 6},
}


def canonical_directions(lattice_name):
    """(cx, cy, cz) in the ordering the stored literature matrix assumes."""
    M = LATTICES[lattice_name]
    rows = CANONICAL_VELOCITY_ROWS[lattice_name]
    zeros = [0] * M.cols
    cx = [int(v) for v in M.row(rows["cx"])] if "cx" in rows else zeros
    cy = [int(v) for v in M.row(rows["cy"])] if "cy" in rows else zeros
    cz = [int(v) for v in M.row(rows["cz"])] if "cz" in rows else zeros
    return list(zip(cx, cy, cz))


def permutation_to_actual(canonical, actual):
    """perm such that canonical[perm[i]] == actual[i], for every i."""
    if len(canonical) != len(actual):
        raise ValueError(f"direction count mismatch: matrix has {len(canonical)}, header has {len(actual)}")
    lookup = {direction: j for j, direction in enumerate(canonical)}
    perm = []
    for i, direction in enumerate(actual):
        if direction not in lookup:
            raise ValueError(f"population {i}'s direction {direction} has no match in the literature matrix")
        perm.append(lookup[direction])
    return perm


def reorder_columns(M, perm):
    return sp.Matrix.hstack(*(M.col(j) for j in perm))


def matrix_for_actual_ordering(lattice_name):
    """The lattice's M, with columns permuted to its header's real population
    order, plus (cx, cy, cz, opp) read from that same header."""
    cx, cy, cz, opp = load_velocity_set(lattice_name)
    actual = list(zip(cx, cy, cz))
    canonical = canonical_directions(lattice_name)
    perm = permutation_to_actual(canonical, actual)
    M_reordered = reorder_columns(LATTICES[lattice_name], perm)
    return M_reordered, cx, cy, cz, opp
