cmake_minimum_required(VERSION 4.5)
include(FetchContent)

FetchContent_Declare(
  UnityTest
  GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
  GIT_TAG        b6763fbd9cedfacaa89e2ad9fd00d615a234e355 # v2.7.0
)
FetchContent_Declare(
  xxHash
  GIT_REPOSITORY https://github.com/Cyan4973/xxHash.git
  GIT_TAG        c87183a77d67f7d37e3d2d1b7eaac5e7c695e4f0 # v0.8.4
  SOURCE_SUBDIR /build/cmake
)

FetchContent_MakeAvailable(UnityTest xxHash)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_SHARED_LIBS OFF)
set(XXHASH_BUILD_XXHSUM OFF)
project(Armadillo)
add_library(Armadillo)
set_property(TARGET Armadillo PROPERTY C_STANDARD 23)
target_include_directories(Armadillo PRIVATE include)
target_include_directories(Armadillo PRIVATE ${xxHash_SOURCE_DIR})
target_link_libraries(Armadillo PRIVATE xxHash::xxhash)
target_sources(Armadillo
  PRIVATE
    src/comparator.c
    src/array_list.c
    src/linked_list.c
    src/doubly_linked_list.c
    src/hash_code.c
    src/hash_map.c
    src/hash_set.c
)

include(CTest)
add_custom_target(BuildTest)
add_dependencies(BuildTest Armadillo)
set(tests
  test_array_list
  test_linked_list
  test_doubly_linked_list
  test_hash_map
  test_hash_set
)
foreach(test IN LISTS tests)
  add_executable(${test} test/${test}.c)
  target_include_directories(${test} PRIVATE include)
  set_property(TARGET ${test} PROPERTY C_STANDARD 23)
  target_link_libraries(${test} unity)
  target_link_libraries(${test} Armadillo)
  add_test(NAME ${test} COMMAND ${test})
  add_dependencies(BuildTest ${test})
endforeach()
