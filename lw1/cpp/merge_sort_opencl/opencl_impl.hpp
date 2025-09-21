#pragma once
#include <vector>
#include <cstddef>
#include <string>

namespace merge_sort_opencl {
    // GPU сортировка слиянием с использованием OpenCL
    bool merge_sort_opencl(std::vector<int>& arr);
    
    // Получить последнюю ошибку
    const std::string& last_error();
}
