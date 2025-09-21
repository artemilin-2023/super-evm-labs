cmake_minimum_required(VERSION 3.16)
project(merge_sort LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройка vcpkg
if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")
endif()

option(ENABLE_OPENCL "Build OpenCL implementation" ON)
option(ENABLE_OPENMP "Build OpenMP parallel implementation" ON)

add_subdirectory(common)
add_subdirectory(merge_sort_single)
add_subdirectory(merge_sort_parallel)

if(ENABLE_OPENCL)
  add_subdirectory(merge_sort_opencl)
  add_compile_definitions(ENABLE_OPENCL)
endif()

add_subdirectory(app)
