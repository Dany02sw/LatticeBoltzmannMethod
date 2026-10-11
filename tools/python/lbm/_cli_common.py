"""Shared helper for building a command's argparse parser.

Used by every command module so each one works two ways with the same
argument definitions: standalone (python -m tools.mrt_utils.generate_mrt ...)
and as a subcommand of the aggregated `lbm` entry point (lbm mrtgen ...).
"""

import argparse


def command_parser(subparsers, name, doc):
    """Build a command's parser: standalone if subparsers is None, else registered under it.

    `doc` is the command module's docstring — its first line becomes the
    one-line summary shown in `lbm --help`, and the full text becomes the
    body of `lbm <name> --help`.
    """
    doc = (doc or "").strip()
    summary = doc.splitlines()[0] if doc else ""
    kwargs = dict(description=doc, formatter_class=argparse.RawDescriptionHelpFormatter)
    if subparsers is None:
        return argparse.ArgumentParser(**kwargs)
    return subparsers.add_parser(name, help=summary, **kwargs)
