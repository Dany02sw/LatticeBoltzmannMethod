#!/usr/bin/env pwsh

# Run from the project root: .\setup_venv.ps1

$ErrorActionPreference = "Stop"

$VENV = ".venv"
$PYTHON = ".\$VENV\Scripts\python.exe"

if (Test-Path -Path $VENV -PathType Container) {
    Write-Host "removing existing $VENV..."
    Remove-Item -Recurse -Force $VENV
}

# Create the virtual environment using Python 3.12
py -3.12 -m venv $VENV

if ($LASTEXITCODE -ne 0) {
    throw "Failed to create virtual environment."
}

& $PYTHON -m pip install --upgrade pip --quiet

if ($LASTEXITCODE -ne 0) {
    throw "Failed to upgrade pip."
}

# Install the project in editable mode with core dependencies
& $PYTHON -m pip install -e . --quiet

if ($LASTEXITCODE -ne 0) {
    throw "Failed to install the project."
}

# Optional: if you want to install optional dependencies like vtk by default, use:
# & $PYTHON -m pip install -e ".[vtk]" --quiet

Write-Host "done - activate with: .\.venv\Scripts\Activate.ps1"