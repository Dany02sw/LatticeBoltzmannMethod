"""Shared dark-theme plotting helpers."""

from pathlib import Path

import matplotlib.pyplot as plt

DARK_BG = "#0d1520"
PANEL_BG = "#111d2c"
BORDER = "#1e3048"
TICK_COL = "#7aaac8"
TITLE_COL = "#4fc3f7"
TEXT_COL = "#c9d8e8"


def style_ax(ax):
    """Apply the dark panel style to a single axes."""
    ax.set_facecolor(PANEL_BG)
    for spine in ax.spines.values():
        spine.set_edgecolor(BORDER)
    ax.tick_params(colors=TICK_COL, labelsize=8)


def colorbar(fig, im, ax, label):
    """Add a colorbar styled to match the dark theme."""
    cb = fig.colorbar(im, ax=ax, fraction=0.046, pad=0.04)
    cb.ax.tick_params(colors=TICK_COL, labelsize=7)
    cb.set_label(label, color=TICK_COL, fontsize=8)


def panel_title(ax, text):
    """Set a monospace panel title in the theme's accent color."""
    ax.set_title(text, color=TITLE_COL, fontsize=9, fontfamily="monospace", pad=6)


def fig_title(fig, src, step, dim, slice_z=None):
    """Set the figure's suptitle with source file, step, and slice info."""
    t = f"LBM debug [{dim}D] — {Path(src).name}"
    if step is not None:
        t += f" — step {step}"
    if slice_z is not None:
        t += f" — z={slice_z}"
    fig.suptitle(t, color=TEXT_COL, fontsize=11, fontfamily="monospace", y=0.98)


def save_or_show(fig, save: bool, src: str):
    """Save the figure to PNG next to the source file, or show it interactively."""
    if save:
        out = Path(src).with_suffix(".png")
        fig.savefig(out, dpi=150, bbox_inches="tight", facecolor=fig.get_facecolor())
        print(f"saved → {out}")
    else:
        plt.show()