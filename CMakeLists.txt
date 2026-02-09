cmake_minimum_required(VERSION 3.15)
project(notion_workout_heatmap)

set(CMAKE_CXX_STANDARD 17)

find_package(cpr CONFIG REQUIRED)

add_executable(notion_client notion_client.cpp)
target_link_libraries(notion_client PRIVATE cpr::cpr)
