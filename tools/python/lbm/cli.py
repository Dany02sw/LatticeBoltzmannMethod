#!/usr/bin/env python3
"""LBM project command-line toolkit."""

import typer

from .mrt import generate_mrt, mrt_clear, mrt_consistency
from .mrt.mrt_matrices import LATTICES

app = typer.Typer(help=__doc__, no_args_is_help=True, add_completion=False)

mrt_app = typer.Typer(help="MRT matrix code generation and consistency checks.", no_args_is_help=True)
app.add_typer(mrt_app, name="mrt")

_LATTICE_CHOICES = sorted(LATTICES.keys())


def _check_lattice_name(lattice):
    if lattice not in LATTICES:
        raise typer.BadParameter(f"unknown lattice '{lattice}'. Choices: {', '.join(_LATTICE_CHOICES)}")


@mrt_app.command("gen-code")
def gen_code(
    lattice: str = typer.Argument(..., help=f"velocity set to generate code for ({', '.join(_LATTICE_CHOICES)})"),
    stdout: bool = typer.Option(False, help="also print the generated code"),
    skip_check: bool = typer.Option(False, "--skip-check", help="skip the velocity-set consistency check"),
):
    """Generate unrolled C++ MRT collision code for a lattice."""
    _check_lattice_name(lattice)
    generate_mrt.run(lattice, stdout=stdout, skip_check=skip_check)


@mrt_app.command("check")
def check(
    lattice: str = typer.Argument(None, help="lattice to check (omit when using --all)"),
    all_: bool = typer.Option(False, "--all", help="check every lattice"),
):
    """Compare every velocity-set header against its MRT matrix."""
    if not all_ and lattice is None:
        raise typer.BadParameter("specify a lattice name, or use --all")
    if lattice is not None:
        _check_lattice_name(lattice)
    mrt_consistency.run(lattice, all_)


@mrt_app.command("clear")
def clear(
    lattice: str = typer.Argument(..., help="lattice to clear, or 'all'"),
    dry_run: bool = typer.Option(False, "--dry-run", help="list files without deleting them"),
):
    """Remove previously generated MRT C++ output files."""
    mrt_clear.run(lattice, dry_run=dry_run)


def main():
    app()


if __name__ == "__main__":
    main()
