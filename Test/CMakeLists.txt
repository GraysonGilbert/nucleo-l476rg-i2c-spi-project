# We are building for the PC now, so we need a minimum CMake version
cmake_minimum_required(VERSION 3.14)

# 1. Automatically fetch GoogleTest and GoogleMock from GitHub
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        release-1.12.1
)
FetchContent_MakeAvailable(googletest)

# 2. Define the test executable
# We compile the test files AND the hardware-agnostic sensor/display classes
add_executable(run_tests
    sensors/test_bmi160.cpp
    ../Hardware/Sensors/bmi160.cpp
    ../Hardware/Displays/is31fl3731.cpp
)

# 3. Tell the compiler where to find the header files (.hpp)
target_include_directories(run_tests PRIVATE
    ../Hardware/Sensors
    ../Hardware/Displays
    ../Hardware/Interfaces
    mocks
)

# 4. Link GoogleTest, GoogleMock, and the default testing main function
target_link_libraries(run_tests PRIVATE gtest_main gmock)

# 5. Enable CTest integration (allows VS Code to discover the tests)
include(GoogleTest)
gtest_discover_tests(run_tests)