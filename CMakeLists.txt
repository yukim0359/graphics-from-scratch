cmake_minimum_required(VERSION 3.24)

# Read when CUDA is enabled inside project(), so this stays above it.
if(NOT DEFINED CMAKE_CUDA_ARCHITECTURES)
  set(CMAKE_CUDA_ARCHITECTURES 90)
endif()

project(graphics_from_scratch LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CUDA_STANDARD 20)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CUDA_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(CUDAToolkit REQUIRED)

add_library(gfx
  src/geometry.cpp
  src/pipeline.cpp
  src/image.cpp
  src/rasterizer/cpu.cpp
  src/rasterizer/cuda.cu
)
target_include_directories(gfx
  PUBLIC include
  PRIVATE src
)
target_compile_options(gfx PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:-O3>
  $<$<COMPILE_LANGUAGE:CUDA>:-O3>
)
target_link_libraries(gfx PUBLIC CUDA::cudart)

add_executable(raster apps/raster.cpp)
target_link_libraries(raster PRIVATE gfx)
target_compile_options(raster PRIVATE -O3)
