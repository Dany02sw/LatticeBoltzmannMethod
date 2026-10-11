#!/usr/bin/env python3
"""Print spatial/temporal convergence rates from a validation-case CSV.

Expected CSV columns (adjust to match your actual convergence-study format):
    resolution, L2_error, Linf_error, ...

CLI usage (after `pip install -e .` from the repo root):
    lbm print-rates <rates.csv>
"""

import sys

import pandas as pd

from .._cli_common import command_parser


def print_rates(df: "pd.DataFrame") -> None:
    """Compute and print convergence rates from a resolution/error table.

    TODO: paste your existing rate-computation logic here (e.g. log-log
    slope between successive resolutions for each error column).
    """
    raise NotImplementedError("paste your existing print_rates logic here")


def main():
    run(_build_parser().parse_args())


def _build_parser(subparsers=None):
    parser = command_parser(subparsers, "print-rates", __doc__)
    parser.add_argument("csv", help="path to the convergence-study CSV")
    return parser


def run(args):
    try:
        df = pd.read_csv(args.csv)
    except (FileNotFoundError, ValueError) as e:
        print(f"error: {e}", file=sys.stderr)
        sys.exit(1)

    print_rates(df)


def add_subparser(subparsers):
    """Register this command under the aggregated `lbm` parser."""
    _build_parser(subparsers).set_defaults(func=run)


if __name__ == "__main__":
    main()
