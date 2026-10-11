#!/usr/bin/env python3
"""Plot spatial/temporal convergence rates from a validation-case CSV.

Expected CSV columns (adjust to match your actual convergence-study format):
    resolution, L2_error, Linf_error, ...

CLI usage (after `pip install -e .` from the repo root):
    lbm plot-rates <rates.csv> [--save]
"""

import sys

import pandas as pd

from .._cli_common import command_parser


def plot_rates(df: "pd.DataFrame", save: bool, src: str) -> None:
    """Plot convergence rates from a resolution/error table.

    TODO: paste your existing plot_rates logic here (reuse tools/viz_utils/_style.py
    for the dark theme if you'd like it to look consistent with the other plots).
    """
    raise NotImplementedError("paste your existing plot_rates logic here")


def main():
    run(_build_parser().parse_args())


def _build_parser(subparsers=None):
    parser = command_parser(subparsers, "plot-rates", __doc__)
    parser.add_argument("csv", help="path to the convergence-study CSV")
    parser.add_argument("--save", action="store_true", help="save figure to PNG instead of showing interactively")
    return parser


def run(args):
    try:
        df = pd.read_csv(args.csv)
    except (FileNotFoundError, ValueError) as e:
        print(f"error: {e}", file=sys.stderr)
        sys.exit(1)

    plot_rates(df, args.save, args.csv)


def add_subparser(subparsers):
    """Register this command under the aggregated `lbm` parser."""
    _build_parser(subparsers).set_defaults(func=run)


if __name__ == "__main__":
    main()
