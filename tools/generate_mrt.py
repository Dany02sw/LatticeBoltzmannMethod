#!/usr/bin/env python3
import sys
import argparse
import sympy as sp

from mrt_matrices import LATTICES

def generate_mrt_cpp_code(lattice_name):
    # Retrieve the selected matrix from the dedicated module
    if lattice_name not in LATTICES:
        print(f"Error: Lattice '{lattice_name}' not found in database.", file=sys.stderr)
        sys.exit(1)
        
    M = LATTICES[lattice_name]
    Q = M.rows
    M_inv = M.inv() # SymPy computes the exact analytical inverse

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