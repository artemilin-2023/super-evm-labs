if(ENABLE_OPENCL)
    find_package(OpenCL QUIET)
    if(OpenCL_FOUND)
        add_library(merge_sort_opencl STATIC
            opencl_impl.cpp
        )
        target_link_libraries(merge_sort_opencl PUBLIC OpenCL::OpenCL)
        target_compile_definitions(merge_sort_opencl PUBLIC ENABLE_OPENCL)
    else()
        message(WARNING "OpenCL not found, using CPU fallback")
        add_library(merge_sort_opencl STATIC
            opencl_impl_simple.cpp
        )
    endif()
else()
    add_library(merge_sort_opencl STATIC
        opencl_impl_simple.cpp
    )
endif()

target_include_directories(merge_sort_opencl PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
