# 1. Minimum CMake version required
cmake_minimum_required(VERSION 3.14)

# 2. Define Project Name and Language
project(OrderBookEngine LANGUAGES CXX)

# 3. Enforce Modern C++ Standard (C++17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. Search for system Threading support
find_package(Threads REQUIRED)

# 5. Main Executable Target (Your live engine)
add_executable(OrderBookEngine
    main.cpp
    OrderBook.cpp
    OrderBook.h
    Order.h
    ThreadSafeQueue.h
)
target_link_libraries(OrderBookEngine PRIVATE Threads::Threads)

# ----------------------------------------------------
# 6. FETCH GOOGLE TEST (Automated Testing Framework)
# ----------------------------------------------------
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# Force runtime library settings for MSVC on Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# 7. Test Executable Target
add_executable(OrderBookTests
    tests.cpp
    OrderBook.cpp
    OrderBook.h
    Order.h
    ThreadSafeQueue.h
)

# Link GTest main runner and threading library
target_link_libraries(OrderBookTests PRIVATE gtest_main Threads::Threads)

include(GoogleTest)
gtest_discover_tests(OrderBookTests)