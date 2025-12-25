
file(GLOB SRC_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_library(balagur_lib STATIC ${SRC_FILES})


target_include_directories(balagur_lib
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)


target_compile_features(balagur_lib PUBLIC cxx_std_17)
