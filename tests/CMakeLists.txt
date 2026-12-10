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
    add_executable(inferyr_tests ${TEST_FILES})
    target_include_directories(inferyr_tests PRIVATE "${PROJECT_SOURCE_DIR}/src")
    target_link_libraries(
        inferyr_tests
        PRIVATE
            inferyr::inferyr
            Catch2::Catch2WithMain
            inferyr_options
    )

    include(Catch)
    catch_discover_tests(inferyr_tests)
endif()
