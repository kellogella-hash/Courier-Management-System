# Courier / Delivery Management System
cmake_minimum_required(VERSION 3.16)

project(CourierSystem
        VERSION 1.0
        DESCRIPTION "Courier and delivery management system demonstrating design patterns"
        LANGUAGES CXX)

# Refuse in-source builds (keeps the source tree clean)
function(disallow_in_source_builds)
  if("${CMAKE_CURRENT_SOURCE_DIR}" STREQUAL "${CMAKE_CURRENT_BINARY_DIR}")
    message(FATAL_ERROR "In-source builds are not allowed. Use: mkdir build && cd build && cmake ..")
  endif()
endfunction()
disallow_in_source_builds()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(COURIER_BUILD_TESTS "Build the unit tests" ON)

# Compiler warnings shared by every target
add_library(courier_warnings INTERFACE)
if(MSVC)
  target_compile_options(courier_warnings INTERFACE /W4)
else()
  target_compile_options(courier_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Core library: all domain logic lives here so the app and the tests share it
file(GLOB COURIER_SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/*.cpp)
add_library(courier_core STATIC ${COURIER_SOURCES})
target_include_directories(courier_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(courier_core PRIVATE courier_warnings)

# Console application
add_executable(courier_app app/main.cpp)
target_link_libraries(courier_app PRIVATE courier_core courier_warnings)

# GoogleTest unit tests, individually registered with CTest
if(COURIER_BUILD_TESTS)
  enable_testing()
  find_package(GTest CONFIG QUIET)
  if(NOT GTest_FOUND)
    include(FetchContent)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
      URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz)
    FetchContent_MakeAvailable(googletest)
  endif(DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
  include(GoogleTest)
  file(GLOB COURIER_TEST_SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/tests/test_*.cpp)
  add_executable(courier_tests ${COURIER_TEST_SOURCES})
  target_link_libraries(courier_tests PRIVATE courier_core courier_warnings GTest::gtest_main)
  gtest_discover_tests(courier_tests DISCOVERY_MODE PRE_TEST)
  add_test(NAME app_demo COMMAND courier_app --demo)
endif()
