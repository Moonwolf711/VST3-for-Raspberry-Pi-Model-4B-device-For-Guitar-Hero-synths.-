cmake_minimum_required(VERSION 3.15)

# Plugin name and settings
set(PLUGIN_NAME "RNBOGuitarPedals")
set(PLUGIN_BUNDLE_NAME "RNBO Guitar Pedals")
set(PLUGIN_VENDOR "GuitarHero")
set(PLUGIN_URL "www.your-domain.com")
set(PLUGIN_EMAIL "info@your-domain.com")

# RNBO sources
set(RNBO_DIR "${RNBO_EXPORT_DIR}")
set(RNBO_SOURCES
    ${RNBO_DIR}/rnbo_source.cpp
    ${RNBO_DIR}/RNBO.cpp
)

# Plugin sources
set(PLUGIN_SOURCES
    rnbo_vst3_processor.cpp
    rnbo_vst3_processor.h
    rnbo_vst3_controller.cpp
    rnbo_vst3_controller.h
    plugin_entry.cpp
    plugin_ids.h
)

# Create VST3 target
smtg_add_vst3plugin(${PLUGIN_NAME} ${PLUGIN_SOURCES})

# Set plugin properties
set_target_properties(${PLUGIN_NAME} PROPERTIES
    BUNDLE TRUE
    OUTPUT_NAME ${PLUGIN_NAME}
)

# Include directories
target_include_directories(${PLUGIN_NAME} PRIVATE
    ${RNBO_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link RNBO sources
target_sources(${PLUGIN_NAME} PRIVATE ${RNBO_SOURCES})

# VST3 SDK libraries
target_link_libraries(${PLUGIN_NAME} PRIVATE
    sdk
    pluginterfaces
)

# Compiler definitions
target_compile_definitions(${PLUGIN_NAME} PRIVATE
    RNBO_USE_FLOAT32=1
)

# Raspberry Pi optimizations
if(BUILD_FOR_RPI4)
    target_compile_options(${PLUGIN_NAME} PRIVATE
        -O3
        -ffast-math
    )
endif()

# Set plugin metadata
smtg_target_set_bundle(${PLUGIN_NAME}
    BUNDLE_IDENTIFIER "com.${PLUGIN_VENDOR}.${PLUGIN_NAME}"
    COMPANY_NAME "${PLUGIN_VENDOR}"
    BUNDLE_VERSION "1.0.0"
)

# Platform-specific settings
if(SMTG_MAC)
    smtg_target_set_bundle(${PLUGIN_NAME} INFOPLIST "${CMAKE_CURRENT_LIST_DIR}/Info.plist" PREPROCESS)
elseif(SMTG_WIN)
    target_sources(${PLUGIN_NAME} PRIVATE resource/plugin.rc)
endif()
