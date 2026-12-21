cmake_minimum_required(VERSION 3.16)
project(twinfold VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

add_library(twinfold_core STATIC src/organise.cpp)
target_include_directories(twinfold_core PUBLIC include)

add_executable(organiser cli/main.cpp)
target_link_libraries(organiser PRIVATE twinfold_core)

add_library(twinfold SHARED src/c_api.cpp)
target_link_libraries(twinfold PRIVATE twinfold_core)

target_compile_definitions(twinfold PRIVATE TWINFOLD_BUILDING_DLL)
set_target_properties(twinfold PROPERTIES CXX_VISIBILITY_PRESET hidden)