#!/usr/bin/env python3
"""Consistency checker between LBM velocity-set headers and their MRT matrices.

Reads (cx, cy, cz, opp) straight from the C++ header of each lattice and
compares them against the corresponding sympy matrix in mrt_matrices.LATTICES.
Row positions are not assumed: momentum rows are located by content, so the
check is independent of how a matrix orders its moments.

CLI usage (after `pip install -e .` from the repo root):
    lbm mrt-check d3q15       # check a single lattice
    lbm mrt-check --all       # check every lattice in LATTICES
"""

import re
import sys

import sympy as sp

from .._cli_common import command_parser
from ._paths import VELOCITY_SETS_DIR
from .mrt_matrices import LATTICES

# Only needed when a lattice's header filename doesn't follow the "<name>.hpp" convention.
HEADER_OVERRIDES = {}


def header_path_for(lattice_name):
    """Resolve the header file path for a given lattice name."""
    filename = HEADER_OVERRIDES.get(lattice_name, f"{lattice_name}.hpp")
    return VELOCITY_SETS_DIR / filename


def extract_array(header_text, name):
    """Extract a std::array<int, N> body (cx, cy, cz, opp, ...) from header source."""
    pattern = rf'std::array<int,\s*\d+>\s*{name}\s*=\s*\{{(.*?)\}};'
    match = re.search(pattern, header_text, re.DOTALL)
    if not match:
        return None  # e.g. cz doesn't exist in a 2D set
    body = re.sub(r'//.*', '', match.group(1))
    return [int(x) for x in body.split(',') if x.strip() != '']


def load_velocity_set(header_path):
    """Read cx, cy, cz, opp straight from a velocity-set header file."""
    text = header_path.read_text()
    cx = extract_array(text, "cx")
    opp = extract_array(text, "opp")
    if cx is None or opp is None:
        raise ValueError(f"{header_path}: could not find cx/opp arrays")
    cy = extract_array(text, "cy") or [0] * len(cx)
    cz = extract_array(text, "cz") or [0] * len(cx)
    return cx, cy, cz, opp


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
    """Run all checks between a velocity set (cx, cy, cz, opp) and matrix M."""
    print(f"=== {name}  (Q={len(cx)}) ===")
    ok = True

    opp_ok = opp_is_consistent(cx, cy, cz, opp)
    print(f"opp[] self-consistent           : {opp_ok}")
    ok &= opp_ok

    for label, target in (("cx", cx), ("cy", cy), ("cz", cz)):
        exact = [r for r in range(M.rows) if list(M.row(r)) == list(target)]
        print(f"row(s) exactly matching {label:<3}      : {exact or 'NONE'}")
        ok &= bool(exact)

    G = M * M.T
    diag_ok = all(G[i, j] == 0 for i in range(M.rows) for j in range(M.cols) if i != j)
    print(f"M rows mutually orthogonal      : {diag_ok}")
    ok &= diag_ok

    print("-- best-effort row identification --")
    lib = monomial_library(cx, cy, cz)
    for r in range(M.rows):
        row = list(M.row(r))
        found = [f"{k}*{lbl}" for lbl, tgt in lib.items() if (k := scalar_matches(row, tgt)) is not None]
        print(f"  row {r:2d}: {', '.join(found) if found else '(not in library)'}")

    print(f"=> overall: {'PASS' if ok else 'FAIL'}\n")
    return ok


def check_lattice(name):
    """Load a lattice's header + matrix and run the full consistency check.

    Returns True/False, or None if the header file could not be found
    (generation can then proceed with a warning instead of hard-failing).
    """
    path = header_path_for(name)
    if not path.exists():
        print(f"=== {name} ===\nSKIPPED: header not found at {path}\n", file=sys.stderr)
        return None
    cx, cy, cz, opp = load_velocity_set(path)
    return check_mrt_consistency(cx, cy, cz, opp, LATTICES[name], name=name)


def main():
    run(_build_parser().parse_args())


def _build_parser(subparsers=None):
    parser = command_parser(subparsers, "mrt-check", __doc__)
    parser.add_argument("lattice", nargs="?", choices=sorted(LATTICES.keys()), help="lattice to check")
    parser.add_argument("--all", action="store_true", help="check every lattice in mrt_matrices.LATTICES")
    return parser


def run(args):
    if not args.all and args.lattice is None:
        print("error: specify a lattice name, or use --all", file=sys.stderr)
        sys.exit(2)

    names = sorted(LATTICES.keys()) if args.all else [args.lattice]
    results = [check_lattice(name) for name in names]
    failed = [n for n, r in zip(names, results) if r is False]

    if failed:
        print(f"FAILED: {', '.join(failed)}", file=sys.stderr)
        sys.exit(1)


def add_subparser(subparsers):
    """Register this command under the aggregated `lbm` parser."""
    _build_parser(subparsers).set_defaults(func=run)


if __name__ == "__main__":
    main()
