cmake_minimum_required(VERSION 3.24)

project(adventofcode)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O3 -g -fno-omit-frame-pointer")

#set(CMAKE_PREFIX_PATH *path/to/ortools*) v9.12
set(CMAKE_PREFIX_PATH /home/arend/help_packages/or-tools_x86_64_Ubuntu-24.04_cpp_v9.12.4544)

find_package(ortools REQUIRED)

add_executable(second second.cpp)

set_target_properties(second PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Binaries
)




target_link_libraries(second ortools::ortools)

