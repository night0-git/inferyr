include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
)
FetchContent_MakeAvailable(Catch2)

file(
    GLOB_RECURSE TEST_FILES
    CONFIGURE_DEPENDS
    "*_test.cpp"
    "${PROJECT_SOURCE_DIR}/src/*_test.cpp"
)

if(TEST_FILES)
    add_executable(unit_tests ${TEST_FILES})
    target_link_libraries(unit_tests PRIVATE Catch2::Catch2WithMain)

    include(Catch)
    catch_discover_tests(unit_tests)
endif()
