add_library(merge_sort_parallel STATIC
    parallel.cpp
)

target_include_directories(merge_sort_parallel PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
