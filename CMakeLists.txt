cmake_minimum_required(VERSION 3.16)

project(sha512simd)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

if (${PROJECT_IS_TOP_LEVEL})
    message(STATUS "Building standalone")
    file(GLOB_RECURSE STANDALONE_SOURCES CONFIGURE_DEPENDS standalone/*.cpp)
    add_executable(${PROJECT_NAME} ${SOURCES} ${STANDALONE_SOURCES})
    target_compile_options(${PROJECT_NAME} PRIVATE -march=native)
else()
    message(STATUS "Building library")
    add_library(${PROJECT_NAME} STATIC ${SOURCES})
endif()

target_include_directories(${PROJECT_NAME}
    PUBLIC
        include
)