cmake_minimum_required(VERSION 3.10)
project(Laba2_Four LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include_directories(${PROJECT_SOURCE_DIR}/include)


add_subdirectory(src)
add_subdirectory(test)


add_executable(main main.cpp)
target_link_libraries(main PRIVATE balagur_lib)
target_include_directories(main PUBLIC ${PROJECT_SOURCE_DIR}/include)

enable_testing()