#pragma once
#include <vector>
#include <cstddef>

namespace merge_sort_parallel {
    // Многопоточная сортировка слиянием
    void merge_sort_parallel(std::vector<int>& arr);
    
    // Вспомогательная функция для слияния двух отсортированных подмассивов
    void merge(std::vector<int>& arr, std::size_t left, std::size_t mid, std::size_t right);
    
    // Рекурсивная функция сортировки с поддержкой многопоточности
    void merge_sort_recursive_parallel(std::vector<int>& arr, std::size_t left, std::size_t right, std::size_t depth = 0);
}
