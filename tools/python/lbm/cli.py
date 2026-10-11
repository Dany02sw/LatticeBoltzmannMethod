#!/usr/bin/env python3
"""LBM project command-line toolkit. Run `lbm <command> --help` for details on any command."""

import argparse

from tools.python.lbm.mrt import mrt_consistency
from tools.python.lbm.mrt import generate_mrt, mrt_clear
from tools.python.lbm.validation import plot_rates
from tools.python.lbm.validation import print_rates
from tools.python.lbm.visualization import export_vtk
from tools.python.lbm.visualization import visualize

# Adding a new command: give the module an add_subparser(subparsers) + run(args)
# (see tools/_cli_common.py and any existing module for the pattern), then list it here.
COMMAND_MODULES = [
    generate_mrt,
    mrt_consistency,
    mrt_clear,
    visualize,
    export_vtk,
    print_rates,
    plot_rates,
]


def main():
    parser = argparse.ArgumentParser(prog="lbm", description=__doc__)
    subparsers = parser.add_subparsers(dest="command", required=True)
    for module in COMMAND_MODULES:
        module.add_subparser(subparsers)

    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
