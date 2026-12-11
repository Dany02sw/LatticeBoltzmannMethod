#!/usr/bin/env pwsh

# Can be run from anywhere: .\tools\python\setup-venv.ps1 from the repo root,
# or .\setup-venv.ps1 after cd-ing into tools\python -- it always installs
# relative to its own location ($PSScriptRoot), not the caller's directory.

$ErrorActionPreference = "Stop"

Push-Location $PSScriptRoot
try {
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

    Write-Host "done - activate with: $PSScriptRoot\.venv\Scripts\Activate.ps1"
}
finally {
    Pop-Location
}
