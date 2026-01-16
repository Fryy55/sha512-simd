cmake_minimum_required(VERSION 3.31)

project(sha512simd)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

if (${PROJECT_IS_TOP_LEVEL})
    #target_compile_options(${PROJECT_NAME} PRIVATE -mavx512)
    file(GLOB_RECURSE STANDALONE_SOURCES CONFIGURE_DEPENDS standalone/*.cpp)
    add_executable(${PROJECT_NAME} ${SOURCES} ${STANDALONE_SOURCES})
else()
    add_library(${PROJECT_NAME} STATIC ${SOURCES})
endif()