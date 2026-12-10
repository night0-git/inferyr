cmake_minimum_required(VERSION 3.28)
project(inferyr VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

option(INFERYR_BUILD_CLI "Build inferyr-cli executable" ${PROJECT_IS_TOP_LEVEL})
option(INFERYR_BUILD_SERVER "Build inferyr-server executable" OFF)
option(INFERYR_BUILD_TESTS "Build unit tests" ${PROJECT_IS_TOP_LEVEL})

add_library(inferyr_options INTERFACE)

set(SANITIZER "" CACHE STRING "Sanitizer to use: ASAN, TSAN, or empty")
set_property(CACHE SANITIZER PROPERTY STRINGS "" "ASAN" "TSAN")
if(SANITIZER STREQUAL "ASAN")
    if(MSVC)
        target_compile_options(inferyr_options INTERFACE /fsanitize=address /Zi)
    else()
        target_compile_options(
            inferyr_options
            INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer -g
        )
        target_link_options(
            inferyr_options
            INTERFACE -fsanitize=address,undefined
        )
    endif()
elseif(SANITIZER STREQUAL "TSAN")
    if(MSVC)
        message(FATAL_ERROR "ThreadSanitizer is not supported on MSVC")
    else()
        target_compile_options(
            inferyr_options
            INTERFACE -fsanitize=thread,undefined -fno-omit-frame-pointer -g
        )
        target_link_options(
            inferyr_options
            INTERFACE -fsanitize=thread,undefined
        )
    endif()
endif()

# External dependencies
include(FetchContent)

FetchContent_Declare(
    threadning
    GIT_REPOSITORY https://github.com/night0-git/threadning.git
    GIT_TAG main
)
FetchContent_MakeAvailable(threadning)

if(INFERYR_BUILD_SERVER)
    # TODO: Fetch http server dependency
endif()

add_subdirectory(src)
add_subdirectory(tools)

if(INFERYR_BUILD_TESTS)
    include(CTest)
    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif()
endif()
