cmake_minimum_required(VERSION 3.24)

project(hello_sycl VERSION 1.0.0 LANGUAGES CXX)

option(BUILD_TESTS "Build tests" ON)
option(ENABLE_WARNINGS_AS_ERRORS "Enable compiler warnings as errors" ON)

include(cmake/CompilerWarnings.cmake)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default to Release mode for fair performance benchmarking
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(matmul src/matrix_multiplication.cpp)
set_project_warnings(matmul WARNINGS_AS_ERRORS ${ENABLE_WARNINGS_AS_ERRORS})

find_package(AdaptiveCpp CONFIG QUIET)
find_package(IntelSYCL QUIET)

if(AdaptiveCpp_FOUND)
    add_sycl_to_target(TARGET matmul SOURCES src/matrix_multiplication.cpp)
elseif(IntelSYCL_FOUND)
    add_sycl_to_target(TARGET matmul SOURCES src/matrix_multiplication.cpp)
else()
    message(FATAL_ERROR "No SYCL compiler found.")
endif()