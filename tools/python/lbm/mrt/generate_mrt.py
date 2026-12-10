#!/usr/bin/env python3
"""Generate unrolled C++ MRT collision code from a sympy transformation matrix.

The matrix is first reordered to the population order the project's own
velocity-set header actually uses (see mrt_reorder.py) -- there's no way to
generate correct code without it, so a missing/unreadable header is a hard
error here, unlike the --skip-check path below, which only skips the
separate diagnostic check (see mrt_consistency.py).
"""

import sympy as sp

from ._paths import OUTPUT_DIR
from .mrt_consistency import check_lattice
from .mrt_reorder import matrix_for_actual_ordering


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
        lines.append(f"f_new[{i}] = {simplified_expr};")
    return lines


def generate_mrt_cpp_code(lattice_name):
    """Build the full generated C++ source for a lattice, as a single string."""
    M, *_ = matrix_for_actual_ordering(lattice_name)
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


def run(lattice_name, stdout=False, skip_check=False):
    if not skip_check:
        result = check_lattice(lattice_name)
        if result is False:
            raise SystemExit(f"Aborting: '{lattice_name}' failed the consistency check.")

    try:
        code = generate_mrt_cpp_code(lattice_name)
    except (FileNotFoundError, ValueError) as error:
        raise SystemExit(f"Aborting: {error}") from None

    out_dir = _ensure_output_dir()
    out_path = out_dir / f"{lattice_name}_mrt.inc"
    out_path.write_text(code)
    print(f"Written: {out_path}")

    if stdout:
        print(code)
