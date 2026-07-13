#!/usr/bin/env python3
"""LBM project command-line toolkit. Run `lbm <command> --help` for details on any command."""

import argparse

from tools.mrt_utils import generate_mrt, mrt_clear, mrt_consistency
from tools.validation_utils import plot_rates, print_rates
from tools.viz_utils import export_vtk, visualize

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
