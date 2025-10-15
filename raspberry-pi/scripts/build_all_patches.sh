#!/bin/bash

# RNBO Patch Build Script for Raspberry Pi
# Builds both phaseshaping_supersaw and RNBO-Pedalboard patches

set -e  # Exit on any error

echo "🚀 Starting RNBO patch builds for Raspberry Pi..."

# Configuration
BUILD_DIR="../builds"
EXPORT_DIR="../../exports"
PATCH_DIR="../../patches"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Function to build a single patch
build_patch() {
    local patch_name=$1
    local patch_file="$PATCH_DIR/${patch_name}.maxpat"
    local build_path="$BUILD_DIR/$patch_name"
    local export_file="$EXPORT_DIR/patch.export.json"

    echo -e "${YELLOW}Building $patch_name...${NC}"

    # Check if patch file exists
    if [ ! -f "$patch_file" ]; then
        echo -e "${RED}Error: Patch file $patch_file not found!${NC}"
        echo "Please export $patch_name from Max to $patch_file first."
        return 1
    fi

    # Check if export file exists
    if [ ! -f "$export_file" ]; then
        echo -e "${RED}Error: Export file $export_file not found!${NC}"
        echo "Please run RNBO export from Max first."
        return 1
    fi

    # Create build directory
    mkdir -p "$build_path"
    cd "$build_path"

    # Create CMakeLists.txt for this patch
    cat > CMakeLists.txt << EOF
cmake_minimum_required(VERSION 3.15)
project(rnbo_${patch_name} VERSION 1.0.0)

# RNBO Configuration
set(RNBO_EXPORT_DIR "$EXPORT_DIR")

# Find required packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(JACK REQUIRED jack)
pkg_check_modules(ALSA REQUIRED alsa)

# Source files
file(GLOB RNBO_SOURCES "\${RNBO_EXPORT_DIR}/*.cpp")

# Create executable
add_executable(rnbo_${patch_name} \${RNBO_SOURCES})

# Include directories
target_include_directories(rnbo_${patch_name} PRIVATE
    "\${RNBO_EXPORT_DIR}"
    "/usr/include"
)

# Link libraries
target_link_libraries(rnbo_${patch_name} PRIVATE
    \${JACK_LIBRARIES}
    \${ALSA_LIBRARIES}
    pthread
    dl
    m
)

# Compiler flags
target_compile_options(rnbo_${patch_name} PRIVATE
    \${JACK_CFLAGS_OTHER}
    \${ALSA_CFLAGS_OTHER}
    -std=c++17
    -O3
    -march=armv8-a
    -mtune=cortex-a72
    -ffast-math
    -funroll-loops
)

# Linker flags
target_link_options(rnbo_${patch_name} PRIVATE
    -Wl,-O1
    -Wl,--as-needed
)

# Set real-time priority
set_target_properties(rnbo_${patch_name} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "\${CMAKE_BINARY_DIR}/bin"
)
EOF

    # Run CMake and build
    mkdir -p build
    cd build

    echo "Running CMake for $patch_name..."
    cmake ..

    echo "Building $patch_name..."
    make -j$(nproc)

    # Copy export files
    cp "$export_file" "./bin/"
    cp "$export_file" "./bin/patch.export.license" 2>/dev/null || true

    echo -e "${GREEN}✓ Successfully built $patch_name${NC}"

    # Return to original directory
    cd ../../..
}

# Function to run performance tests
run_performance_test() {
    local patch_name=$1
    local build_path="$BUILD_DIR/$patch_name/build/bin"

    if [ -f "$build_path/rnbo_$patch_name" ]; then
        echo -e "${YELLOW}Running performance test for $patch_name...${NC}"

        # Set real-time priority and run for 10 seconds
        chrt -f 99 "$build_path/rnbo_$patch_name" --input hw:1,0 --output hw:1,0 &
        local pid=$!

        # Monitor for 10 seconds
        sleep 10

        # Check if still running and kill
        if kill -0 $pid 2>/dev/null; then
            kill $pid
            echo -e "${GREEN}✓ Performance test completed for $patch_name${NC}"
        else
            echo -e "${RED}✗ Performance test failed for $patch_name${NC}"
        fi
    fi
}

# Main build process
echo -e "${YELLOW}=== Building phaseshaping_supersaw ===${NC}"
build_patch "phaseshaping_supersaw" || {
    echo -e "${RED}Failed to build phaseshaping_supersaw${NC}"
    exit 1
}

echo -e "${YELLOW}=== Building Rnbo-Pedalboard ===${NC}"
build_patch "Rnbo-Pedalboard" || {
    echo -e "${RED}Failed to build Rnbo-Pedalboard${NC}"
    exit 1
}

# Run performance tests if requested
if [ "$1" = "--test" ]; then
    echo -e "${YELLOW}=== Running Performance Tests ===${NC}"
    run_performance_test "phaseshaping_supersaw"
    run_performance_test "Rnbo-Pedalboard"
fi

echo -e "${GREEN}🎉 All patches built successfully!${NC}"
echo ""
echo "Built executables are available in:"
echo "  - $BUILD_DIR/phaseshaping_supersaw/build/bin/rnbo_phaseshaping_supersaw"
echo "  - $BUILD_DIR/Rnbo-Pedalboard/build/bin/rnbo_Rnbo-Pedalboard"
echo ""
echo "To run on Raspberry Pi:"
echo "  cd $BUILD_DIR/phaseshaping_supersaw/build/bin"
echo "  ./rnbo_phaseshaping_supersaw --input hw:1,0 --output hw:1,0 --osc-in 8000"
echo ""
echo "  cd $BUILD_DIR/Rnbo-Pedalboard/build/bin"
echo "  ./rnbo_Rnbo-Pedalboard --input hw:1,0 --output hw:1,0 --osc-in 8000"