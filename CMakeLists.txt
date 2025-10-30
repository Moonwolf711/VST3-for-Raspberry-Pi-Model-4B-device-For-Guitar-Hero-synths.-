cmake_minimum_required(VERSION 3.10)
project(RNBO_RPi_SO VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Raspberry Pi 4 specific optimizations
if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm" OR CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=armv8-a -mtune=cortex-a72 -mfpu=neon-fp-armv8 -mfloat-abi=hard")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -ffast-math -ftree-vectorize")
endif()

# Additional optimization flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -fPIC")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")

# RNBO export directory
set(RNBO_EXPORT_DIR "${CMAKE_SOURCE_DIR}/rnbo-export" CACHE PATH "Path to RNBO export directory")

# Check if RNBO export directory exists
if(NOT EXISTS ${RNBO_EXPORT_DIR})
    message(WARNING "RNBO export directory not found: ${RNBO_EXPORT_DIR}")
    message(STATUS "Please export your RNBO patch to C++ and place it in the rnbo-export directory")
endif()

# Function to create RNBO shared object library
function(add_rnbo_so TARGET_NAME RNBO_CPP_FILE)
    add_library(${TARGET_NAME} SHARED ${RNBO_CPP_FILE})

    target_include_directories(${TARGET_NAME} PRIVATE
        ${RNBO_EXPORT_DIR}
        ${CMAKE_SOURCE_DIR}/src
    )

    # Link required libraries
    target_link_libraries(${TARGET_NAME} PRIVATE
        pthread
        m
        dl
    )

    # Set output properties
    set_target_properties(${TARGET_NAME} PROPERTIES
        PREFIX "lib"
        SUFFIX ".so"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    )

    # Install rules
    install(TARGETS ${TARGET_NAME}
        LIBRARY DESTINATION lib
    )
endfunction()

# Auto-discover RNBO C++ files in export directory
file(GLOB RNBO_CPP_FILES "${RNBO_EXPORT_DIR}/*.cpp")

if(RNBO_CPP_FILES)
    message(STATUS "Found RNBO C++ files:")
    foreach(CPP_FILE ${RNBO_CPP_FILES})
        get_filename_component(FILE_NAME ${CPP_FILE} NAME_WE)
        message(STATUS "  - ${FILE_NAME}")

        # Create shared library for each RNBO export
        add_rnbo_so(${FILE_NAME} ${CPP_FILE})
    endforeach()
else()
    message(STATUS "No RNBO C++ files found in ${RNBO_EXPORT_DIR}")
    message(STATUS "To build: Export your RNBO patch to C++ and place .cpp files in rnbo-export/")
endif()

# Optional: Build example host application
option(BUILD_HOST "Build RNBO host application" OFF)
if(BUILD_HOST)
    add_subdirectory(src)
endif()
