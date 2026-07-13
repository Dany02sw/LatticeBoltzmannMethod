#!/usr/bin/env bash
# Run from the project root: bash setup_venv.sh
set -e

VENV=".venv"

if [ -d "$VENV" ]; then
    echo "removing existing $VENV..."
    rm -rf "$VENV"
fi

python3 -m venv "$VENV"
"$VENV/bin/pip" install --upgrade pip --quiet

# Install the project in editable mode with core dependencies
"$VENV/bin/pip" install -e . --quiet

# Optional: if you want to install optional dependencies like vtk by default, use:
# "$VENV/bin/pip" install -e .[vtk] --quiet

echo "done — activate with: source .venv/bin/activate"
echo "or add to ~/.bashrc:  alias actlbm='source \"\$(git rev-parse --show-toplevel)/.venv/bin/activate\"'"