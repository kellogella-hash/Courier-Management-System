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

# Unit tests: every tests/test_*.cpp becomes its own executable registered with CTest
if(COURIER_BUILD_TESTS)
  enable_testing()
  file(GLOB COURIER_TEST_SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/tests/test_*.cpp)
  foreach(test_source ${COURIER_TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_include_directories(${test_name} PRIVATE ${PROJECT_SOURCE_DIR}/tests)
    target_link_libraries(${test_name} PRIVATE courier_core courier_warnings)
    add_test(NAME ${test_name} COMMAND ${test_name})
  endforeach()

  # Smoke test: the scripted demo of the full application must run successfully
  add_test(NAME app_demo COMMAND courier_app --demo)
endif()
