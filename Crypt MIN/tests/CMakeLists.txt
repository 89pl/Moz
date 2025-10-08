cmake_minimum_required(VERSION 3.10)
project(CryptoMiningWormTests)

# Find Catch2
find_package(Catch2 3.0 REQUIRED)

# Test source files
set(TEST_SOURCES
    test_miner.cpp
)

# Create test executable
add_executable(crypto-mining-worm-tests ${TEST_SOURCES})

# Link Catch2
target_link_libraries(crypto-mining-worm-tests
    Catch2::Catch2
)

# Include directories
target_include_directories(crypto-mining-worm-tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

# Add test
add_test(NAME crypto-mining-worm-tests COMMAND crypto-mining-worm-tests)