add_library(merge_sort_single STATIC
    single.cpp
)

target_include_directories(merge_sort_single PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
