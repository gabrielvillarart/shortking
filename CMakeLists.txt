# -------------------------------------------------------
#
# Debug project generation and compilation command:
#   cmake -B build -DCMAKE_BUILD_TYPE=Debug
#   cmake --build build --config Debug
#
# Release project generation and compilation command:
#   cmake -B build -DCMAKE_BUILD_TYPE=Release
#   cmake --build build --config Release
#
# -------------------------------------------------------
cmake_minimum_required(VERSION 3.20)
project(shortking LANGUAGES CXX)

# -------------------------------------------------------
# Workspace-style settings
# -------------------------------------------------------
set(EXTERNALS_DIR "${CMAKE_SOURCE_DIR}/external")
set(SOURCE_DIR    "${CMAKE_SOURCE_DIR}/source")

# Include directories (similar to Premake tables)
set(INCLUDE_JSON  "${EXTERNALS_DIR}/json/include")
set(INCLUDE_ASIO  "${EXTERNALS_DIR}/asio/asio/include")
set(INCLUDE_CROW  "${EXTERNALS_DIR}/crow/include")

# -------------------------------------------------------
# Build configurations
# -------------------------------------------------------
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enable multiprocess compilation (MSVC only)
if(MSVC)
    add_compile_options(/MP)
endif()

# Add architecture
set(CMAKE_SYSTEM_PROCESSOR "x64")

# Add AVX flag
if(MSVC)
    add_compile_options(/arch:AVX)
else()
    add_compile_options(-mavx)
endif()

# -------------------------------------------------------
# Output directories
# Matches: binaries/<system>-<config>/
# -------------------------------------------------------# Detect platform (lowercase)
string(TOLOWER "${CMAKE_SYSTEM_NAME}" PLATFORM)
string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" ARCH)
if (ARCH STREQUAL "x86_64" OR ARCH STREQUAL "amd64")
    set(ARCH "x64")
elseif (ARCH STREQUAL "i386" OR ARCH STREQUAL "i686")
    set(ARCH "x86")
endif()
if (CMAKE_CONFIGURATION_TYPES)
    set(CONFIG "$<LOWER_CASE:$<CONFIG>>")
else()
    string(TOLOWER "${CMAKE_BUILD_TYPE}" CONFIG)
endif()

# Output directory pattern:
set(OUTPUT_DIR "${CMAKE_SOURCE_DIR}/binaries/${PLATFORM}-${ARCH}-${CONFIG}")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${OUTPUT_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${OUTPUT_DIR}")

# -------------------------------------------------------
# Source collection (equivalent to source/**.hpp, .cpp)
# -------------------------------------------------------
file(GLOB_RECURSE PROJECT_SOURCES
    "${SOURCE_DIR}/*.cpp"
    "${SOURCE_DIR}/*.hpp"
)

# -------------------------------------------------------
# Project
# -------------------------------------------------------
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${SOURCE_DIR}
    ${INCLUDE_JSON}
    ${INCLUDE_ASIO}
    ${INCLUDE_CROW}
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    ASIO_STANDALONE
    CROW_ENABLE_SSL
)

# -------------------------------------------------------
# Platform-specific definitions
# -------------------------------------------------------
if(WIN32)
    target_compile_definitions(${PROJECT_NAME} PRIVATE OS_WINDOWS)
elseif(UNIX)
    target_compile_definitions(${PROJECT_NAME} PRIVATE OS_LINUX)
endif()

# -------------------------------------------------------
# Config-specific flags (Debug / Release)
# -------------------------------------------------------
target_compile_definitions(${PROJECT_NAME} PRIVATE
    $<$<CONFIG:Debug>:BUILD_DEBUG>
    $<$<CONFIG:Release>:BUILD_RELEASE>
)

# Debug symbols on/off
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    # symbols enabled by default
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(${PROJECT_NAME} PRIVATE -O3)
endif()

# -------------------------------------------------------
# Linking
# -------------------------------------------------------
if(UNIX)
    target_link_libraries(${PROJECT_NAME}
        ssl
        crypto
        pthread
    )
endif()
