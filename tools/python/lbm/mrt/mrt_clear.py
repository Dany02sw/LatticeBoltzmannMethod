#!/usr/bin/env python3
"""
Recursively remove previously generated MRT C++ output files.

A file is deleted only if it contains the auto-generated marker comment
written by generate_mrt.py, so hand-written files are never touched even if
their name happens to match.
"""

from ._paths import REPO_ROOT
from .mrt_matrices import LATTICES

# Directories never worth walking into. "tools" is the Python toolchain's own
# source: generate_mrt.py's template and this file's own MARKER_PREFIX/SUFFIX
# literally contain the marker text, so without this exclusion "mrt-clear
# all" deletes the tool's own files.
SKIP_DIRS = {".git", ".venv", "venv", "__pycache__", "node_modules", "build", "tools"}

# Only C++ snippets are ever generated, so restricting to these extensions is
# a second guard against matching the marker text inside a Python source file
# (e.g. this module's own MARKER_PREFIX/SUFFIX definitions, or the f-string
# template in generate_mrt.py) wherever it may end up.
GENERATED_FILE_SUFFIXES = {".inc", ".hpp", ".h", ".cpp", ".cc", ".cxx"}

MARKER_PREFIX = "AUTOMATICALLY GENERATED FOR "
MARKER_SUFFIX = " - DO NOT EDIT"


def _iter_project_files(root):
    for path in root.rglob("*"):
        if path.is_dir():
            continue
        if path.suffix not in GENERATED_FILE_SUFFIXES:
            continue
        if SKIP_DIRS & set(path.relative_to(root).parts):
            continue
        yield path


def _matches(path, lattice_name):
    try:
        text = path.read_text(errors="ignore")
    except OSError:
        return False
    if lattice_name == "all":
        return MARKER_PREFIX in text and MARKER_SUFFIX in text
    return f"{MARKER_PREFIX}{lattice_name.upper()}{MARKER_SUFFIX}" in text


def clear_lattice(lattice_name, root=REPO_ROOT, dry_run=False):
    """Delete every generated file for `lattice_name` (or 'all') found under root."""
    removed = []
    for path in _iter_project_files(root):
        if _matches(path, lattice_name):
            removed.append(path)
            if not dry_run:
                path.unlink()
    return removed


def run(lattice_name, dry_run=False):
    valid = sorted(LATTICES.keys()) + ["all"]
    if lattice_name not in valid:
        raise SystemExit(f"error: '{lattice_name}' is not a known lattice (or 'all'). Choices: {', '.join(valid)}")

    removed = clear_lattice(lattice_name, dry_run=dry_run)
    verb = "Would remove" if dry_run else "Removed"

    if not removed:
        print(f"Nothing to remove for '{lattice_name}'.")
        return

    for path in removed:
        print(f"{verb}: {path.relative_to(REPO_ROOT)}")
    print(f"{verb} {len(removed)} file(s).")
