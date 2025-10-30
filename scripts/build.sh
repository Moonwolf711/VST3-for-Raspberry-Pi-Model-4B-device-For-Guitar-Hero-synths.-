#!/bin/bash
# RNBO Shared Object Build Script for Raspberry Pi 4

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${GREEN}RNBO Shared Object Builder for Raspberry Pi 4${NC}"
echo "================================================"

# Check if we're on a Raspberry Pi
if [ -f /proc/device-tree/model ]; then
    MODEL=$(cat /proc/device-tree/model)
    echo -e "${YELLOW}Detected device: ${MODEL}${NC}"
fi

# Build directory
BUILD_DIR="build"
BUILD_TYPE="${1:-Release}"

echo -e "\n${GREEN}Build Configuration:${NC}"
echo "  Build Type: ${BUILD_TYPE}"
echo "  Build Directory: ${BUILD_DIR}"

# Check for RNBO exports
if [ ! -d "rnbo-export" ] || [ -z "$(ls -A rnbo-export/*.cpp 2>/dev/null)" ]; then
    echo -e "\n${YELLOW}Warning: No RNBO C++ files found in rnbo-export/${NC}"
    echo "Please export your RNBO patch to C++ and place it in the rnbo-export directory."
    echo ""
    echo "Steps to export from RNBO:"
    echo "  1. Open your RNBO patch in Max/MSP"
    echo "  2. Click on the RNBO object and select 'Export'"
    echo "  3. Choose 'C++ Source Code' as the export target"
    echo "  4. Save the exported files to the rnbo-export/ directory"
    echo ""
    read -p "Continue anyway? (y/N) " -n 1 -r
    echo
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        exit 1
    fi
fi

# Create build directory
echo -e "\n${GREEN}Creating build directory...${NC}"
mkdir -p ${BUILD_DIR}
cd ${BUILD_DIR}

# Run CMake
echo -e "\n${GREEN}Running CMake...${NC}"
cmake .. \
    -DCMAKE_BUILD_TYPE=${BUILD_TYPE} \
    -DRNBO_EXPORT_DIR=../rnbo-export

# Build
echo -e "\n${GREEN}Building shared objects...${NC}"
CORES=$(nproc)
echo "Using ${CORES} cores for compilation"
make -j${CORES}

# Check if build was successful
if [ $? -eq 0 ]; then
    echo -e "\n${GREEN}Build successful!${NC}"
    echo -e "\nGenerated shared objects:"
    if [ -d "lib" ]; then
        ls -lh lib/*.so 2>/dev/null || echo "No .so files found"
    fi
    echo -e "\n${GREEN}Shared objects are located in: ${BUILD_DIR}/lib/${NC}"
else
    echo -e "\n${RED}Build failed!${NC}"
    exit 1
fi

# Optional: Copy to system library path
read -p "Install to /usr/local/lib? (requires sudo) (y/N) " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]]; then
    echo -e "\n${GREEN}Installing shared objects...${NC}"
    sudo make install
    sudo ldconfig
    echo -e "${GREEN}Installation complete!${NC}"
fi

echo -e "\n${GREEN}Done!${NC}"
