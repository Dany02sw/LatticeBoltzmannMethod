#!/usr/bin/env bash
# Run from the project root: bash tools/setup_venv.sh
set -e

VENV=".venv"
REQUIREMENTS="tools/requirements.txt"

if [ ! -f "$REQUIREMENTS" ]; then
    echo "error: $REQUIREMENTS not found — run from project root"
    exit 1
fi

if [ -d "$VENV" ]; then
    echo "removing existing $VENV..."
    rm -rf "$VENV"
fi

python3 -m venv "$VENV"
"$VENV/bin/pip" install --upgrade pip --quiet
"$VENV/bin/pip" install -r "$REQUIREMENTS" --quiet

echo "done — activate with: source .venv/bin/activate"
echo "or add to ~/.bashrc:  alias actlbm='source \"\$(git rev-parse --show-toplevel)/.venv/bin/activate\"'"