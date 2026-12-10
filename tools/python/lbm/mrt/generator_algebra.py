"""
Python mirror of lbm/velocity/detail/{generator_kind,generators,extract_directions}.hpp.

A velocity set's direction array isn't a literal list of numbers in its
header (e.g. d2q9.hpp) -- it's a `SetDescriptor<D, generators, weights>`
built at compile time from a short list of GeneratorKind values. To get the
*actual* (cx, cy, cz, opp) a lattice uses, this module re-runs that same
construction in Python instead of trying to read numbers that aren't there.

Kept in sync by hand with the three headers above; if one of them changes
(a new GeneratorKind, a different truncation rule, ...), update this file to
match.
"""

from enum import Enum, auto


class GeneratorKind(Enum):
    E1 = auto()
    E2 = auto()
    E3 = auto()
    E1PlusE2 = auto()
    E1MinusE2 = auto()
    E2PlusE3 = auto()
    E2MinusE3 = auto()
    E1PlusE3 = auto()
    E1MinusE3 = auto()
    E1PlusE2PlusE3 = auto()
    E1MinusE2PlusE3 = auto()
    E1PlusE2MinusE3 = auto()
    E1MinusE2MinusE3 = auto()


# Mirrors generator_kind.hpp's named blocks.
CARTESIAN_BLOCK = [GeneratorKind.E1, GeneratorKind.E2, GeneratorKind.E3]
EDGE_BLOCK = [
    GeneratorKind.E1PlusE2, GeneratorKind.E1MinusE2,
    GeneratorKind.E2PlusE3, GeneratorKind.E2MinusE3,
    GeneratorKind.E1PlusE3, GeneratorKind.E1MinusE3,
]
CORNER_BLOCK = [
    GeneratorKind.E1PlusE2PlusE3, GeneratorKind.E1MinusE2PlusE3,
    GeneratorKind.E1PlusE2MinusE3, GeneratorKind.E1MinusE2MinusE3,
]

NAMED_BLOCKS = {
    "cartesian_block": CARTESIAN_BLOCK,
    "edge_block": EDGE_BLOCK,
    "corner_block": CORNER_BLOCK,
}

# Mirrors generators.hpp's e1/e2/e3 and their +/- combinations.
_E1, _E2, _E3 = (1, 0, 0), (0, 1, 0), (0, 0, 1)


def _add(a, b):
    return tuple(x + y for x, y in zip(a, b))


def _sub(a, b):
    return tuple(x - y for x, y in zip(a, b))


_BASE_VECTORS_3D = {
    GeneratorKind.E1: _E1,
    GeneratorKind.E2: _E2,
    GeneratorKind.E3: _E3,
    GeneratorKind.E1PlusE2: _add(_E1, _E2),
    GeneratorKind.E1MinusE2: _sub(_E1, _E2),
    GeneratorKind.E2PlusE3: _add(_E2, _E3),
    GeneratorKind.E2MinusE3: _sub(_E2, _E3),
    GeneratorKind.E1PlusE3: _add(_E1, _E3),
    GeneratorKind.E1MinusE3: _sub(_E1, _E3),
    GeneratorKind.E1PlusE2PlusE3: _add(_add(_E1, _E2), _E3),
    GeneratorKind.E1MinusE2PlusE3: _add(_sub(_E1, _E2), _E3),
    GeneratorKind.E1PlusE2MinusE3: _sub(_add(_E1, _E2), _E3),
    GeneratorKind.E1MinusE2MinusE3: _sub(_sub(_E1, _E2), _E3),
}


def generator_vector(kind, d):
    """Mirrors Generators::get<D>(kind) + its truncate<D>: the 3D base
    vector for `kind`, truncated to `d` components (every dropped component
    must be zero, same as the C++ truncate<D> check)."""
    vec3 = _BASE_VECTORS_3D[kind]
    truncated, dropped = vec3[:d], vec3[d:]
    if any(component != 0 for component in dropped):
        raise ValueError(f"{kind.name} has a non-zero component beyond dimension {d}")
    return truncated


def generators_q_for(num_generators):
    """Mirrors extractGeneratorsIndices<N>: generator n sits at q = 2n + 1."""
    return [2 * n + 1 for n in range(num_generators)]


def direction_set_from_generators(generators, d):
    """Mirrors extractDirectionSet<D>: rest at q=0, then each generator's
    vector at its q and the negated vector right after it at q+1.

    Returns (directions, generators_q): directions[q] is a `d`-tuple,
    generators_q[n] is the q assigned to generators[n].
    """
    generators_q = generators_q_for(len(generators))
    q_count = 2 * len(generators) + 1
    directions = [None] * q_count
    directions[0] = (0,) * d
    for kind, q in zip(generators, generators_q):
        vec = generator_vector(kind, d)
        directions[q] = vec
        directions[q + 1] = tuple(-c for c in vec)
    return directions, generators_q


def opp_from_generators_q(generators_q, q_count):
    """Mirrors extractOppIndices<N>: each generator pair is its own opposite."""
    opp = [None] * q_count
    opp[0] = 0
    for q in generators_q:
        opp[q] = q + 1
        opp[q + 1] = q
    return opp
