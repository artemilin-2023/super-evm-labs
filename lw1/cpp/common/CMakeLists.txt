add_library(common STATIC merge_sort_common.cpp)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
