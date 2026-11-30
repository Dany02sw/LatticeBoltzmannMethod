#!/usr/bin/env python3
"""
Recursively remove previously generated MRT C++ output files.

A file is deleted only if it contains the auto-generated marker comment
written by generate_mrt.py, so hand-written files are never touched even if
their name happens to match.

CLI usage (after `pip install -e .` from the repo root):
    lbm mrt-clear d3q15              # remove generated files for one lattice
    lbm mrt-clear all                # remove generated files for every lattice
    lbm mrt-clear all --dry-run      # preview without deleting anything
"""

from pathlib import Path

from .._cli_common import command_parser
from ._paths import REPO_ROOT
from .mrt_matrices import LATTICES

# directories never worth walking into
SKIP_DIRS = {".git", ".venv", "venv", "__pycache__", "node_modules", "build"}

MARKER_PREFIX = "AUTOMATICALLY GENERATED FOR "
MARKER_SUFFIX = " - DO NOT EDIT"


def _iter_project_files(root):
    for path in root.rglob("*"):
        if path.is_dir():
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


def main():
    run(_build_parser().parse_args())


def _build_parser(subparsers=None):
    parser = command_parser(subparsers, "mrt-clear", __doc__)
    parser.add_argument("lattice", choices=sorted(LATTICES.keys()) + ["all"], help="lattice to clear, or 'all'")
    parser.add_argument("--dry-run", action="store_true", help="list files without deleting them")
    return parser


def run(args):
    removed = clear_lattice(args.lattice, dry_run=args.dry_run)
    verb = "Would remove" if args.dry_run else "Removed"

    if not removed:
        print(f"Nothing to remove for '{args.lattice}'.")
        return

    for path in removed:
        print(f"{verb}: {path.relative_to(REPO_ROOT)}")
    print(f"{verb} {len(removed)} file(s).")


def add_subparser(subparsers):
    """Register this command under the aggregated `lbm` parser."""
    _build_parser(subparsers).set_defaults(func=run)


if __name__ == "__main__":
    main()
