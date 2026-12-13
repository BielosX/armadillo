cmake_minimum_required(VERSION 4.5)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(Armadillo)
add_executable(Armadillo)
set_property(TARGET Armadillo PROPERTY C_STANDARD 23)
target_include_directories(Armadillo PRIVATE include)
target_sources(Armadillo
  PRIVATE
    src/main.c
    src/comparator.c
    src/array_list.c
    src/linked_list.c
)
