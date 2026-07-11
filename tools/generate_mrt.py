#!/usr/bin/env python3
import sys
import argparse
import re
import sympy as sp

from pathlib import Path

from mrt_matrices import LATTICES

# Root of the repo, relative to this script (tools/generate_mrt.py -> root/)
REPO_ROOT = Path(__file__).resolve().parent.parent
VELOCITY_SETS_DIR = REPO_ROOT / "velocity" / "sets"

# Maps each lattice name to its header filename and which M-row corresponds to jx/jy/jz.
# Populate this as you add lattices; row indices depend on the monomial ordering chosen for M.
LATTICE_INFO = {
    "d3q19": {
        "header": "d3q19.hpp",
        "row_map": {"cx": 3, "cy": 5, "cz": 7},
    },
    # "d2q9": { "header": "d2q9.hpp", "row_map": {"cx": ..., "cy": ...} },
    # ...
}


def extract_array(header_path, name):
    text = header_path.read_text()
    pattern = rf'std::array<int,\s*\d+>\s*{name}\s*=\s*\{{(.*?)\}};'
    match = re.search(pattern, text, re.DOTALL)
    if not match:
        return None  # e.g. cz doesn't exist in a 2D set
    body = re.sub(r'//.*', '', match.group(1))
    return [int(x) for x in body.split(',') if x.strip() != '']


def extract_velocity_components(header_path, dim):
    names = ['cx', 'cy', 'cz'][:dim]
    return {name: extract_array(header_path, name) for name in names}


def validate_row_alignment(lattice_name, M):
    info = LATTICE_INFO.get(lattice_name)
    if info is None:
        print(f"Warning: no LATTICE_INFO entry for '{lattice_name}', skipping row alignment check.", file=sys.stderr)
        return

    header_path = VELOCITY_SETS_DIR / info["header"]
    if not header_path.exists():
        print(f"Warning: header '{header_path}' not found, skipping row alignment check.", file=sys.stderr)
        return

    dim = len(info["row_map"])   # number of components (cx, cy[, cz]) tells us D
    components = extract_velocity_components(header_path, dim)

    for name, values in components.items():
        if values is None:
            continue
        row = info["row_map"][name]
        m_row = M.row(row).tolist()[0]
        assert m_row == values, (
            f"{lattice_name}: M row {row} ({name}) does not match {info['header']}::{name}\n"
            f"  M row : {m_row}\n"
            f"  header: {values}"
        )

    print(f"// Row alignment check passed for {lattice_name} against {info['header']}", file=sys.stderr)


def generate_mrt_cpp_code(lattice_name):
    if lattice_name not in LATTICES:
        print(f"Error: Lattice '{lattice_name}' not found in database.", file=sys.stderr)
        sys.exit(1)

    M = LATTICES[lattice_name]
    Q = M.rows

    validate_row_alignment(lattice_name, M)

    M_inv = M.inv()

    print("// ===============================================")
    print(f"// AUTOMATICALLY GENERATED FOR {lattice_name.upper()} - DO NOT EDIT")
    print("// ===============================================\n")

    # --- 1) CREATE SYMBOLIC VARIABLES ---
    # We create symbols like f0, f1, f2 and m0, m1, m2
    f = [sp.Symbol(f'f[{i}]') for i in range(Q)]
    m = [sp.Symbol(f'm[{i}]') for i in range(Q)]

    # --- 2) FORWARD TRANSFORMATION: m = M * f ---
    print("// --- Forward Transformation (Populations -> Moments) ---")
    for i in range(Q):
        row_terms = []
        
        # Handle the first column (j = 0) to keep it neat without a leading '+'
        w0 = M[i, 0]
        if w0 == 0:
            row_terms.append(" " * 8)
        elif w0 == 1:
            row_terms.append("    f[0]")
        elif w0 == -1:
            row_terms.append("   -f[0]")
        else:
            row_terms.append(f"{w0}*f[0]".rjust(8))
            
        # Handle all subsequent columns (j > 0) with strict column widths
        for j in range(1, Q):
            w = M[i, j]
            if w == 0:
                row_terms.append(" " * 9) # Maintain perfect column spacing if the coefficient is 0
            else:
                sign = "+" if w > 0 else "-"
                abs_w = abs(w)
                coeff_str = f"{abs_w}*" if abs_w != 1 else ""
                f_str = f"f[{j}]"
                
                # Formats to 9 characters wide: e.g., "+ 2*f[5] " or "-   f[1] "
                term = f"{sign} {coeff_str:>2}{f_str:<5}"
                row_terms.append(term)
                
        # Join the terms and clean up any trailing spaces before the semicolon
        equation = "".join(row_terms).rstrip()
        print(f"m[{i:<2}] = {equation};")

    print("\n// [Insert your Equilibrium and Relaxation logic here]\n")

    # --- 3) BACKWARD TRANSFORMATION: f_new = M_inv * m ---
    # We compute the backward transformation from the post-collision moments
    populations_equations = M_inv * sp.Matrix(m)

    print("// --- Backward Transformation (Moments -> New Populations) ---")
    for i in range(Q):
        simplified_expr = sp.simplify(populations_equations[i])
        # C++ needs double division, so we ensure floats or proper syntax if fractions appear
        print(f"g.f_new(idx, {i}) = {simplified_expr};")

if __name__ == "__main__":
    # Setup runtime command line argument parsing
    parser = argparse.ArgumentParser(description="Generate unrolled C++ MRT collision code.")
    parser.add_argument("lattice", choices=LATTICES.keys(), help="The velocity set to generate code for")
    
    args = parser.parse_args()
    generate_mrt_cpp_code(args.lattice)