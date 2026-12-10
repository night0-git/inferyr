if(INFERYR_BUILD_CLI)
    add_executable(inferyr-cli cli/main.cpp)
    set_target_properties(inferyr-cli PROPERTIES OUTPUT_NAME inferyr)
    target_link_libraries(inferyr-cli PRIVATE inferyr::inferyr inferyr_options)
endif()

if(INFERYR_BUILD_SERVER)
    add_executable(inferyr-server server/main.cpp)
    target_link_libraries(
        inferyr-server
        PRIVATE inferyr::inferyr inferyr_options
    )
endif()
