import sympy as sp

# Database of MRT transformation matrices (M) for different velocity sets

LATTICES = {
    "d1q3": sp.Matrix([
        [ 1,  1,  1],  # rho
        [ 0,  1, -1],  # jx
        [-2,  1,  1]   # e
    ]),
    
    "d2q5": sp.Matrix([
        [ 1,  1,  1,  1,  1],  # rho
        [ 0,  1,  0, -1,  0],  # jx
        [ 0,  0,  1,  0, -1],  # jy
        [-4,  1,  1,  1,  1],  # e
        [ 0,  1, -1,  1, -1]   # ghost
    ]),
    
    "d2q9": sp.Matrix([
        [ 1,  1,  1,  1,  1,  1,  1,  1,  1], # rho
        [-4, -1, -1, -1, -1,  2,  2,  2,  2], # e
        [ 4, -2, -2, -2, -2,  1,  1,  1,  1], # eps
        [ 0,  1,  0, -1,  0,  1, -1, -1,  1], # jx
        [ 0, -2,  0,  2,  0,  1, -1, -1,  1], # qx
        [ 0,  0,  1,  0, -1,  1,  1, -1, -1], # jy
        [ 0,  0, -2,  0,  2,  1,  1, -1, -1], # qy
        [ 0,  1, -1,  1, -1,  0,  0,  0,  0], # pxx
        [ 0,  0,  0,  0,  0,  1, -1,  1, -1]  # pxy
    ])
}