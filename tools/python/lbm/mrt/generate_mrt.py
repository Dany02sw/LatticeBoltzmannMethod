#!/usr/bin/env python3
"""Generate unrolled C++ MRT collision code from a sympy transformation matrix.

Runs the velocity-set/matrix consistency check first (see mrt_consistency.py),
then writes the generated code to mrt_cpp_codes_output/<lattice>_mrt.inc.

CLI usage (after `pip install -e .` from the repo root):
    lbm mrtgen d3q15                   # check, generate, save to file
    lbm mrtgen d3q15 --stdout          # also print the generated code
    lbm mrtgen d3q15 --skip-check      # skip the consistency check
"""

import argparse
import sys

import sympy as sp

from .._cli_common import command_parser
from ._paths import OUTPUT_DIR
from .mrt_consistency import check_lattice
from .mrt_matrices import LATTICES


def _field_widths(M, Q):
    """Digit width of the largest |coefficient| in M, plus the f[] index width."""
    max_abs = max((abs(v) for v in M), default=1) or 1
    coeff_width = len(str(max_abs))
    idx_width = len(str(Q - 1))
    f_width = idx_width + 3  # "f[" + digits + "]"
    return coeff_width, f_width, idx_width


def _format_term(w, j, coeff_width, f_width, is_leading):
    """Format one 'sign coeff*f[j]' term; every term has the same total width."""
    total_width = 2 + (coeff_width + 1) + f_width
    if w == 0:
        return " " * total_width
    f_str = f"f[{j}]".ljust(f_width)
    abs_w = int(abs(w))
    coeff_str = f"{abs_w:>{coeff_width}}*" if abs_w != 1 else " " * (coeff_width + 1)
    if is_leading:
        sign = "  " if w > 0 else "- "
    else:
        sign = "+ " if w > 0 else "- "
    return sign + coeff_str + f_str


def _forward_transform_lines(M, Q, coeff_width, f_width, idx_width):
    lines = ["// --- Forward Transformation (Populations -> Moments) ---"]
    for i in range(Q):
        terms = [_format_term(M[i, j], j, coeff_width, f_width, is_leading=(j == 0)) for j in range(Q)]
        equation = "".join(terms).rstrip()
        lines.append(f"m[{i:<{idx_width}}] = {equation};")
    return lines


def _backward_transform_lines(M, Q):
    m = [sp.Symbol(f'm[{i}]') for i in range(Q)]
    populations_equations = M.inv() * sp.Matrix(m)
    lines = ["// --- Backward Transformation (Moments -> New Populations) ---"]
    for i in range(Q):
        simplified_expr = sp.simplify(populations_equations[i])
        lines.append(f"g.f_new(idx, {i}) = {simplified_expr};")
    return lines


def generate_mrt_cpp_code(lattice_name):
    """Build the full generated C++ source for a lattice, as a single string."""
    M = LATTICES[lattice_name]
    Q = M.rows
    coeff_width, f_width, idx_width = _field_widths(M, Q)

    lines = [
        "// ===============================================",
        f"// AUTOMATICALLY GENERATED FOR {lattice_name.upper()} - DO NOT EDIT",
        "// ===============================================",
        "",
        *_forward_transform_lines(M, Q, coeff_width, f_width, idx_width),
        "",
        "// [Insert your Equilibrium and Relaxation logic here]",
        "",
        *_backward_transform_lines(M, Q),
    ]
    return "\n".join(lines) + "\n"


def _ensure_output_dir():
    """Create the output folder and a self-contained .gitignore inside it."""
    OUTPUT_DIR.mkdir(exist_ok=True)
    gitignore = OUTPUT_DIR / ".gitignore"
    if not gitignore.exists():
        gitignore.write_text("*\n!.gitignore\n")
    return OUTPUT_DIR


def main():
    run(_build_parser().parse_args())


def _build_parser(subparsers=None):
    parser = command_parser(subparsers, "mrtgen", __doc__)
    parser.add_argument("lattice", choices=sorted(LATTICES.keys()), help="the velocity set to generate code for")
    parser.add_argument("--stdout", action="store_true", help="also print the generated code")
    parser.add_argument("--skip-check", action="store_true", help="skip the velocity-set consistency check")
    return parser


def run(args):
    if not args.skip_check:
        result = check_lattice(args.lattice)
        if result is False:
            print(f"Aborting: '{args.lattice}' failed the consistency check.", file=sys.stderr)
            sys.exit(1)

    code = generate_mrt_cpp_code(args.lattice)

    out_dir = _ensure_output_dir()
    out_path = out_dir / f"{args.lattice}_mrt.inc"
    out_path.write_text(code)
    print(f"Written: {out_path}")

    if args.stdout:
        print(code)


def add_subparser(subparsers):
    """Register this command under the aggregated `lbm` parser."""
    _build_parser(subparsers).set_defaults(func=run)


if __name__ == "__main__":
    main()
