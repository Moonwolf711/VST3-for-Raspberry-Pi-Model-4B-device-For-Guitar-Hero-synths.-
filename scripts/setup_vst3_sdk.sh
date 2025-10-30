#!/bin/bash

# Setup script for VST3 SDK
# This script downloads and sets up the VST3 SDK for building

set -e

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
VST3_SDK_DIR="$PROJECT_ROOT/vst3sdk"

echo "=== VST3 SDK Setup Script ==="
echo "Project root: $PROJECT_ROOT"

# Check if VST3 SDK already exists
if [ -d "$VST3_SDK_DIR" ]; then
    echo "VST3 SDK already exists at $VST3_SDK_DIR"
    read -p "Do you want to re-download it? (y/N): " -n 1 -r
    echo
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        echo "Skipping download."
        exit 0
    fi
    rm -rf "$VST3_SDK_DIR"
fi

# Clone VST3 SDK
echo "Downloading VST3 SDK..."
cd "$PROJECT_ROOT"
git clone --recursive https://github.com/steinbergmedia/vst3sdk.git

echo ""
echo "=== VST3 SDK Setup Complete ==="
echo "SDK installed at: $VST3_SDK_DIR"
echo ""
echo "Next steps:"
echo "1. Export your RNBO patch as C++ code"
echo "2. Place the exported files in: $PROJECT_ROOT/rnbo_export/"
echo "3. Run: mkdir build && cd build"
echo "4. Run: cmake .."
echo "5. Run: make"
