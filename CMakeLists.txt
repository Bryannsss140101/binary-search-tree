cmake_minimum_required(VERSION 3.16)
project(BinarySearchTree LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Header-only library
add_library(bst INTERFACE)
target_include_directories(bst INTERFACE include)

add_executable(BinarySearchTree examples/main.cpp)
target_link_libraries(BinarySearchTree PRIVATE bst)

include(CTest)
if (BUILD_TESTING)
    add_executable(bst_test tests/bst_test.cpp)
    target_link_libraries(bst_test PRIVATE bst)
    add_test(NAME bst_test COMMAND bst_test)
endif ()
