"""
Filesystem locations shared by the MRT toolchain.

Kept in one place so a project layout change (e.g. moving the headers
folder) only needs to be fixed here, not in every script.
"""

from pathlib import Path

# This file lives at <repo_root>/tools/python/lbm/mrt/_paths.py.
REPO_ROOT = Path(__file__).resolve().parents[4]
VELOCITY_SETS_DIR = REPO_ROOT / "include" / "lbm" / "velocity" / "sets"
OUTPUT_DIR = REPO_ROOT / "mrt_cpp_codes_output"
