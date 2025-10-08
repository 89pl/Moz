cmake_minimum_required(VERSION 3.10)
project(CryptoMiningWorm VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Platform-specific settings
if(WIN32)
    add_definitions(-DWIN32_LEAN_AND_MEAN)
    add_definitions(-DNOMINMAX)
    add_definitions(-DUNICODE)
    add_definitions(-D_UNICODE)
endif()

# Find required packages
find_package(Threads REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/miner.cpp
    src/rootkit.cpp
    src/propagator.cpp
    src/logger.cpp
    src/infection_handler.cpp
    src/android_transmitter.cpp
    src/discord_connector.cpp
    src/persistence.cpp
    src/anti_debug.cpp
    src/kernel_rootkit.cpp
)

# Header files
set(HEADERS
    src/miner.h
    src/rootkit.h
    src/propagator.h
    src/logger.h
    src/infection_handler.h
    src/android_transmitter.h
    src/discord_connector.h
    src/persistence.h
    src/anti_debug.h
    src/kernel_rootkit.h
)

# Test files
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Create executable
add_executable(crypto-mining-worm ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(crypto-mining-worm
    Threads::Threads
)

# Windows-specific libraries
if(WIN32)
    target_link_libraries(crypto-mining-worm
        ws2_32
        wininet
        iphlpapi
    )
endif()

# Compiler-specific flags
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(crypto-mining-worm PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -O2
    )
endif()

# Set output directory
set_target_properties(crypto-mining-worm PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Install rules
install(TARGETS crypto-mining-worm
    RUNTIME DESTINATION bin
)

# Include directories
target_include_directories(crypto-mining-worm PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

# Configuration file
configure_file(
    config.json
    ${CMAKE_BINARY_DIR}/config.json
    COPYONLY
)

# Copy XMRig binary
if(EXISTS "${CMAKE_SOURCE_DIR}/src/xmrig/xmrig-win/xmrig-6.24.0/xmrig.exe")
    configure_file(
        "${CMAKE_SOURCE_DIR}/src/xmrig/xmrig-win/xmrig-6.24.0/xmrig.exe"
        ${CMAKE_BINARY_DIR}/xmrig.exe
        COPYONLY
    )
endif()

# Package creation
add_custom_target(package
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/package
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/src ${CMAKE_BINARY_DIR}/package/src
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/docs ${CMAKE_BINARY_DIR}/package/docs
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_BINARY_DIR}/config.json ${CMAKE_BINARY_DIR}/package/
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_BINARY_DIR}/crypto-mining-worm ${CMAKE_BINARY_DIR}/package/
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_BINARY_DIR}/xmrig.exe ${CMAKE_BINARY_DIR}/package/
    COMMAND ${CMAKE_COMMAND} -E tar czf ${CMAKE_BINARY_DIR}/crypto-mining-worm-${PROJECT_VERSION}.tar.gz -C ${CMAKE_BINARY_DIR} package
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)