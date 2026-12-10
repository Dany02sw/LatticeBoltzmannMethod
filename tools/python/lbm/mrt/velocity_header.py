"""
Read a velocity set's actual (cx, cy, cz, opp) straight from its header.

A header like d2q9.hpp has no literal `c = {...}` array to read: it declares

    using D2Q9 = detail::SetDescriptor<2, std::array{GeneratorKind::E1, ...}, ...>;

and the direction/opp arrays are built at compile time from that generator
list (see generator_algebra.py, a Python mirror of the same construction).
So instead of parsing numbers, this module parses the generator list itself
-- a `std::array{GeneratorKind::X, ...}` literal, a `concatenate(block, ...)`
of named blocks from generator_kind.hpp, or a mix of both -- and replays the
construction in Python.
"""

import re

from ._paths import VELOCITY_SETS_DIR
from .generator_algebra import (
    GeneratorKind,
    NAMED_BLOCKS,
    direction_set_from_generators,
    opp_from_generators_q,
)

HEADER_OVERRIDES = {}  # only needed when a header's filename isn't "<lattice>.hpp"


def header_path_for(lattice_name):
    filename = HEADER_OVERRIDES.get(lattice_name, f"{lattice_name}.hpp")
    return VELOCITY_SETS_DIR / filename


def _split_top_level(text, sep=","):
    """Split on `sep`, ignoring occurrences nested inside (), {}, [] or <>."""
    opens, closes = "({[<", ")}]>"
    depth = 0
    parts, current = [], []
    for ch in text:
        if ch in opens:
            depth += 1
        elif ch in closes:
            depth -= 1
        if ch == sep and depth == 0:
            parts.append("".join(current))
            current = []
        else:
            current.append(ch)
    parts.append("".join(current))
    return [p.strip() for p in parts if p.strip() != ""]


def _set_descriptor_args(header_text, alias_name):
    """The top-level template arguments of
    `using <alias_name> = [detail::]SetDescriptor<ARGS>;`, as raw text."""
    pattern = rf"\busing\s+{re.escape(alias_name)}\s*=\s*(?:detail::)?SetDescriptor\s*<"
    match = re.search(pattern, header_text)
    if not match:
        return None
    depth = 1
    start = match.end()
    for i in range(start, len(header_text)):
        if header_text[i] == "<":
            depth += 1
        elif header_text[i] == ">":
            depth -= 1
            if depth == 0:
                return _split_top_level(header_text[start:i], ",")
    return None  # unbalanced '<...>': malformed header


def _parse_generator_expr(expr):
    """A generator-list expression -> an ordered list of GeneratorKind.

    Handles an inline `std::array{GeneratorKind::X, ...}`, a
    `[detail::]concatenate(arg, ...)` of such expressions and/or named
    blocks, or a bare named block.
    """
    expr = expr.strip()

    match = re.match(r"^(?:detail::)?concatenate\s*\((.*)\)$", expr, re.DOTALL)
    if match:
        generators = []
        for arg in _split_top_level(match.group(1), ","):
            generators.extend(_parse_generator_expr(arg))
        return generators

    match = re.match(r"^std::array\s*\{(.*)\}$", expr, re.DOTALL)
    if match:
        names = re.findall(r"GeneratorKind::(\w+)", match.group(1))
        if not names:
            raise ValueError(f"no GeneratorKind:: entries found in: {expr!r}")
        return [GeneratorKind[name] for name in names]

    block_name = expr.removeprefix("detail::").strip()
    if block_name in NAMED_BLOCKS:
        return list(NAMED_BLOCKS[block_name])

    raise ValueError(f"don't know how to read a generator list from: {expr!r}")


def load_velocity_set(lattice_name):
    """Read (cx, cy, cz, opp) for `lattice_name`, rebuilt from its header's
    own generator list rather than read as numeric literals."""
    path = header_path_for(lattice_name)
    if not path.exists():
        raise FileNotFoundError(f"no header found for '{lattice_name}' at {path}")
    text = path.read_text()
    alias = lattice_name.upper()

    args = _set_descriptor_args(text, alias)
    if not args or len(args) < 2:
        raise ValueError(f"{path}: could not find 'using {alias} = ...SetDescriptor<D, generators, ...>'")

    dim = int(args[0])
    generators = _parse_generator_expr(args[1])

    directions, generators_q = direction_set_from_generators(generators, dim)
    opp = opp_from_generators_q(generators_q, len(directions))

    cx = [v[0] for v in directions]
    cy = [v[1] if dim >= 2 else 0 for v in directions]
    cz = [v[2] if dim >= 3 else 0 for v in directions]
    return cx, cy, cz, opp
