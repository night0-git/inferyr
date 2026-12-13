add_library(inferyr
    engine.cpp
    config.cpp
    encoding/byte_level_bpe.cpp
)
add_library(inferyr::inferyr ALIAS inferyr)

target_sources(
    inferyr
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS "${PROJECT_SOURCE_DIR}/include"
            FILES "${PROJECT_SOURCE_DIR}/include/inferyr/engine.h"
)

target_include_directories(inferyr PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

target_compile_features(inferyr PUBLIC cxx_std_23)
target_link_libraries(
    inferyr
    PUBLIC threadning::threadning
    PRIVATE inferyr_options
)
