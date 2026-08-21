cmake_minimum_required(VERSION 4.4.2)
project(cMakes VERSION 1.0)
add_executable(cMakes src/main.cpp)

add_subdirectory(lib/MyLib)

target_include_directories(cMakes PUBLIC lib/MyLib)
target_link_libraries(cMakes PUBLIC MyLib)



