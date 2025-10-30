cmake_minimum_required(VERSION 3.15)

project(RNBOGuitarPedalsVST3 VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options for Raspberry Pi optimization
option(ENABLE_ARM_NEON "Enable ARM NEON optimizations" ON)
option(BUILD_FOR_RPI4 "Build optimized for Raspberry Pi 4" ON)

# Raspberry Pi 4 specific compiler flags
if(BUILD_FOR_RPI4)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mcpu=cortex-a72 -mfpu=neon-fp-armv8")
    if(ENABLE_ARM_NEON)
        add_definitions(-DUSE_ARM_NEON)
    endif()
endif()

# VST3 SDK path (will be downloaded or specified)
set(VST3_SDK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/vst3sdk" CACHE PATH "Path to VST3 SDK")

# RNBO export path
set(RNBO_EXPORT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/rnbo_export" CACHE PATH "Path to RNBO C++ export")

# Check if VST3 SDK exists
if(NOT EXISTS "${VST3_SDK_ROOT}/CMakeLists.txt")
    message(STATUS "VST3 SDK not found. Please run setup script to download it.")
endif()

# Check if RNBO export exists
if(NOT EXISTS "${RNBO_EXPORT_DIR}")
    message(STATUS "RNBO export directory not found at ${RNBO_EXPORT_DIR}")
    message(STATUS "Please export your RNBO patch and place it in the rnbo_export directory")
endif()

# Add VST3 SDK
if(EXISTS "${VST3_SDK_ROOT}/CMakeLists.txt")
    add_subdirectory(${VST3_SDK_ROOT} vst3sdk_build)

    # Add the plugin source directory
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/source")
        add_subdirectory(source)
    endif()
endif()
