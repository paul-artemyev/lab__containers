cmake_minimum_required(VERSION 3.10)
project(ContainerBenchmark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")

add_executable(benchmark
    main.cpp
    measurements/measure_00_push_back.cpp
    measurements/measure_01_insert.cpp
    measurements/measure_02_erase.cpp
    measurements/measure_03_push_front.cpp
    measurements/measure_04_pop_front.cpp
    measurements/measure_05_tree_insert.cpp
    measurements/measure_06_traversal.cpp
    measurements/measure_07_random_access.cpp
)

target_include_directories(benchmark PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
