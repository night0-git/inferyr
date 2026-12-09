cmake_minimum_required(VERSION 3.28)
project(inferyr VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

include(FetchContent)

FetchContent_Declare(
    thread_pool
    GIT_REPOSITORY https://github.com/night0-git/thread-pool.git
    GIT_TAG main
)
FetchContent_MakeAvailable(thread_pool)

add_executable(inferyr src/main.cpp)
target_link_libraries(inferyr PRIVATE thread_pool::thread_pool)

set(SANITIZER "" CACHE STRING "Sanitizer to use: ASAN, TSAN, or empty")
set_property(CACHE SANITIZER PROPERTY STRINGS "" "ASAN" "TSAN")
if(SANITIZER STREQUAL "ASAN")
    if(MSVC)
        target_compile_options(inferyr PRIVATE /fsanitize=address /Zi)
    else()
        target_compile_options(
            inferyr
            PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -g
        )
        target_link_options(inferyr PRIVATE -fsanitize=address,undefined)
    endif()
elseif(SANITIZER STREQUAL "TSAN")
    if(MSVC)
        message(FATAL_ERROR "ThreadSanitizer is not supported on MSVC")
    else()
        target_compile_options(
            inferyr
            PRIVATE -fsanitize=thread,undefined -fno-omit-frame-pointer -g
        )
        target_link_options(inferyr PRIVATE -fsanitize=thread,undefined)
    endif()
endif()

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
