include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)


set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests01 tests01.cpp)
target_include_directories(tests01 PUBLIC ${PROJECT_SOURCE_DIR}/include)


include(GoogleTest)
target_link_libraries(tests01 PRIVATE balagur_lib gtest gtest_main)
gtest_discover_tests(tests01)
