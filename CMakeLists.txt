cmake_minimum_required(VERSION 3.16)

project(SpaceInvaders LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_executable(cpu_diagnostic
    cpu_test/cpu_diagnostic.cpp
    src/i8080.cpp
    src/instructions.cpp
    src/memory.cpp
    unit/test_support/io_devices.cpp
)
target_include_directories(cpu_diagnostic PRIVATE
    unit/test_support
    include
)
set_property(TARGET cpu_diagnostic PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")

if(BUILD_TESTING)
    include(FetchContent)

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(cpu_unit_tests
        unit/test_add.cpp
        unit/test_branch.cpp
        unit/test_call.cpp
        unit/test_inc_dec.cpp
        unit/test_io_special.cpp
        unit/test_logical.cpp
        unit/test_mov.cpp
        unit/test_stack.cpp
        src/i8080.cpp
        src/instructions.cpp
        src/memory.cpp
        unit/test_support/io_devices.cpp
    )
    target_include_directories(cpu_unit_tests PRIVATE
        unit/test_support
        include
    )
    target_link_libraries(cpu_unit_tests PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(cpu_unit_tests)
endif()
