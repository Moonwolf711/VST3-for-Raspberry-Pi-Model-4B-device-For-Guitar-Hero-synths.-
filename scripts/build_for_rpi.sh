#!/bin/bash

# Cross-compilation script for Raspberry Pi 4B
# This script can be run on a Linux host to cross-compile for ARM

set -e

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$PROJECT_ROOT/build-rpi"

echo "=== RNBO Guitar Pedals VST3 - Raspberry Pi Build ==="

# Check if we're on a Raspberry Pi or cross-compiling
if [ -f /proc/device-tree/model ] && grep -q "Raspberry Pi" /proc/device-tree/model; then
    echo "Detected Raspberry Pi - Building natively"
    CROSS_COMPILE=0
else
    echo "Cross-compiling for Raspberry Pi"
    CROSS_COMPILE=1
fi

# Install dependencies if on Raspberry Pi
if [ $CROSS_COMPILE -eq 0 ]; then
    echo "Installing dependencies..."
    sudo apt-get update
    sudo apt-get install -y \
        build-essential \
        cmake \
        git \
        libasound2-dev \
        libx11-dev \
        libxrandr-dev \
        libxinerama-dev \
        libxcursor-dev \
        libfreetype6-dev
fi

# Create build directory
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure CMake
if [ $CROSS_COMPILE -eq 1 ]; then
    # Cross-compilation (requires ARM toolchain)
    if ! command -v arm-linux-gnueabihf-g++ &> /dev/null; then
        echo "Error: ARM cross-compiler not found"
        echo "Install with: sudo apt-get install g++-arm-linux-gnueabihf"
        exit 1
    fi

    cmake .. \
        -DCMAKE_BUILD_TYPE=Release \
        -DBUILD_FOR_RPI4=ON \
        -DENABLE_ARM_NEON=ON \
        -DCMAKE_SYSTEM_NAME=Linux \
        -DCMAKE_SYSTEM_PROCESSOR=ARM \
        -DCMAKE_C_COMPILER=arm-linux-gnueabihf-gcc \
        -DCMAKE_CXX_COMPILER=arm-linux-gnueabihf-g++
else
    # Native compilation on Raspberry Pi
    cmake .. \
        -DCMAKE_BUILD_TYPE=Release \
        -DBUILD_FOR_RPI4=ON \
        -DENABLE_ARM_NEON=ON
fi

# Build
echo "Building..."
make -j$(nproc)

echo ""
echo "=== Build Complete ==="
echo "VST3 plugin built at: $BUILD_DIR"
echo ""
echo "To install on Raspberry Pi:"
echo "  sudo mkdir -p /usr/local/lib/vst3"
echo "  sudo cp -r RNBOGuitarPedals.vst3 /usr/local/lib/vst3/"
