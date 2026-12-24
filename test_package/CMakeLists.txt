cmake_minimum_required(VERSION 4.5)
project(test_package)

find_package(n0f4x-cpp-helpers CONFIG REQUIRED)

add_executable(${PROJECT_NAME})
target_link_libraries(${PROJECT_NAME} PRIVATE n0f4x::cpp-helpers)
target_sources(${PROJECT_NAME} PRIVATE src/main.cpp)
