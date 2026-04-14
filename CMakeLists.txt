cmake_minimum_required(VERSION 3.20)
project(mini_redis)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE PRE_TEST)


# ---- main library ----
add_library(
    mini_redis_lib
    src/key_value_store.cpp
    src/command_processor.cpp
    src/server.cpp
)   
target_include_directories(mini_redis_lib PUBLIC include)

# ---- main executable ----
add_executable(mini_redis src/main.cpp)
target_link_libraries(mini_redis PRIVATE mini_redis_lib)

# ---- Google Test ----
include (FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# ---- test executable ----
add_executable(mini_redis_tests
    tests/key_value_store_test.cpp
    tests/command_processor_test.cpp
    tests/key_value_store_expiry_test.cpp
)
target_link_libraries(mini_redis_tests PRIVATE mini_redis_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(mini_redis_tests)





