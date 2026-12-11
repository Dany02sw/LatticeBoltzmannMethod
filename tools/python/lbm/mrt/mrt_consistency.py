#!/usr/bin/env python3
"""Consistency checker between LBM velocity-set headers and their MRT matrices.

Reorders each lattice's literature matrix to the population ordering its
velocity-set header actually uses (see mrt_reorder.py), then checks: opp[]
is self-consistent, the reordered matrix's jx/jy/jz rows equal the header's
own cx/cy/cz, and its rows are mutually orthogonal. Row positions are not
assumed: momentum rows are located by content, so the check is independent
of how a matrix orders its moments.
"""

import sys

import sympy as sp

from .mrt_matrices import LATTICES
from .mrt_reorder import matrix_for_actual_ordering
from .velocity_header import header_path_for


def opp_is_consistent(cx, cy, cz, opp):
    """Check that opp[i] indexes the velocity opposite to velocity i."""
    q = len(cx)
    return all(
        (cx[i], cy[i], cz[i]) == (-cx[opp[i]], -cy[opp[i]], -cz[opp[i]])
        for i in range(q)
    )


def scalar_matches(row, target):
    """Return the rational scale k such that row == k * target, or None."""
    scale = None
    for i in range(len(target)):
        if target[i] != 0:
            scale = sp.Rational(row[i], target[i]) if row[i] != 0 else sp.Integer(0)
            break
    if scale is None or scale == 0:
        return None
    return scale if row == [scale * t for t in target] else None


def monomial_library(cx, cy, cz):
    """Standard low-order LBM moment monomials evaluated on a velocity set."""
    q = len(cx)
    c2 = [cx[i] ** 2 + cy[i] ** 2 + cz[i] ** 2 for i in range(q)]
    return {
        "1": [1] * q,
        "cx": list(cx), "cy": list(cy), "cz": list(cz),
        "c2-2": [v - 2 for v in c2],
        "3cx2-c2": [3 * cx[i] ** 2 - c2[i] for i in range(q)],
        "3cy2-c2": [3 * cy[i] ** 2 - c2[i] for i in range(q)],
        "3cz2-c2": [3 * cz[i] ** 2 - c2[i] for i in range(q)],
        "cy2-cz2": [cy[i] ** 2 - cz[i] ** 2 for i in range(q)],
        "cz2-cx2": [cz[i] ** 2 - cx[i] ** 2 for i in range(q)],
        "cx2-cy2": [cx[i] ** 2 - cy[i] ** 2 for i in range(q)],
        "cx*cy": [cx[i] * cy[i] for i in range(q)],
        "cy*cz": [cy[i] * cz[i] for i in range(q)],
        "cz*cx": [cz[i] * cx[i] for i in range(q)],
        "cx*cy*cz": [cx[i] * cy[i] * cz[i] for i in range(q)],
        "cx*(cy2-cz2)": [cx[i] * (cy[i] ** 2 - cz[i] ** 2) for i in range(q)],
        "cy*(cz2-cx2)": [cy[i] * (cz[i] ** 2 - cx[i] ** 2) for i in range(q)],
        "cz*(cx2-cy2)": [cz[i] * (cx[i] ** 2 - cy[i] ** 2) for i in range(q)],
    }


def check_mrt_consistency(cx, cy, cz, opp, M, name=""):
    """Run all checks between a velocity set (cx, cy, cz, opp) and matrix M
    (already reordered to that velocity set's population order)."""
    print(f"=== {name}  (Q={len(cx)}) ===")
    ok = True

    opp_ok = opp_is_consistent(cx, cy, cz, opp)
    print(f"opp[] self-consistent           : {opp_ok}")
    ok &= opp_ok

    for label, target in (("cx", cx), ("cy", cy), ("cz", cz)):
        if not any(target):
            # Identically zero in lower dimensions (no cy in 1D, no cz below 3D):
            # there's no matching row to look for, so skip rather than fail.
            print(f"row(s) exactly matching {label:<3}      : (identically zero, skipped)")
            continue
        exact = [r for r in range(M.rows) if list(M.row(r)) == list(target)]
        print(f"row(s) exactly matching {label:<3}      : {exact or 'NONE'}")
        ok &= bool(exact)

    G = M * M.T
    diag_ok = all(G[i, j] == 0 for i in range(M.rows) for j in range(M.cols) if i != j)
    print(f"M rows mutually orthogonal      : {diag_ok}")
    ok &= diag_ok

    # Informational only, no bearing on PASS/FAIL above: the library only
    # covers the common named moments (rho, jx/jy/jz, the stress tensor...).
    # Higher-order / basis-specific moments (energy, heat flux, ...) will
    # legitimately show "(not in library)" even on a lattice that passes.
    print("-- best-effort row identification (informational only) --")
    lib = monomial_library(cx, cy, cz)
    for r in range(M.rows):
        row = list(M.row(r))
        found = [f"{k}*{lbl}" for lbl, tgt in lib.items() if (k := scalar_matches(row, tgt)) is not None]
        print(f"  row {r:2d}: {', '.join(found) if found else '(not in library)'}")

    print(f"=> overall: {'PASS' if ok else 'FAIL'}\n")
    return ok


def check_lattice(name):
    """Reorder `name`'s matrix to its header's population order and check it.

    Returns True/False, or None if the header file could not be found
    (generation then hard-fails separately -- it has no fallback ordering
    to generate against).
    """
    path = header_path_for(name)
    if not path.exists():
        print(f"=== {name} ===\nSKIPPED: header not found at {path}\n", file=sys.stderr)
        return None
    M, cx, cy, cz, opp = matrix_for_actual_ordering(name)
    return check_mrt_consistency(cx, cy, cz, opp, M, name=name)


def run(lattice, check_all):
    names = sorted(LATTICES.keys()) if check_all else [lattice]
    results = [check_lattice(name) for name in names]
    failed = [n for n, r in zip(names, results) if r is False]
    if failed:
        print(f"FAILED: {', '.join(failed)}", file=sys.stderr)
        raise SystemExit(1)
