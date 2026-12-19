# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================

# --------------------------------------------------
# Target Configuration
# --------------------------------------------------

set(PICO_BOARD pico2 CACHE STRING "Board type")
set(PICO_PLATFORM rp2350-arm-s CACHE STRING "Architecture")

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --------------------------------------------------
# SDK and FreeRTOS
# --------------------------------------------------

include(pico_sdk_import.cmake)

set(FREERTOS_KERNEL_PATH
    "${CMAKE_CURRENT_LIST_DIR}/lib/FreeRTOS-Kernel"
)

set(FREERTOS_PORT_PATH
    "${FREERTOS_KERNEL_PATH}/portable/ThirdParty/Community-Supported-Ports/GCC/RP2350_ARM_NTZ"
)

if(NOT EXISTS "${FREERTOS_PORT_PATH}/FreeRTOS_Kernel_import.cmake")
    message(FATAL_ERROR
        "FreeRTOS is missing. Run: git submodule update --init --recursive"
    )
endif()

include("${FREERTOS_PORT_PATH}/FreeRTOS_Kernel_import.cmake")

# --------------------------------------------------
# Project Name - Change this for new projects
# --------------------------------------------------

# Set the project name here under Project_Name
project(<Project_Name> C CXX ASM)

pico_sdk_init()

# --------------------------------------------------
# Source Files
# --------------------------------------------------

add_executable(${PROJECT_NAME}
    src/main.cpp
)

# --------------------------------------------------
# Include Directories
# --------------------------------------------------

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
    ${CMAKE_CURRENT_LIST_DIR}/config
)

# --------------------------------------------------
# Libraries
# --------------------------------------------------

target_link_libraries(${PROJECT_NAME} PRIVATE
    pico_stdlib
    FreeRTOS-Kernel
    FreeRTOS-Kernel-Heap4
)

# --------------------------------------------------
# USB and UART
# --------------------------------------------------

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

# --------------------------------------------------
# Output
# --------------------------------------------------

pico_set_program_name(${PROJECT_NAME} "${PROJECT_NAME}")
pico_set_program_version(${PROJECT_NAME} "1.0")

pico_add_extra_outputs(${PROJECT_NAME})