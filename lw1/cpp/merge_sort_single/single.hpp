#pragma once
#include <vector>
#include <cstddef>

namespace merge_sort_single {
    // Однопоточная сортировка слиянием
    void merge_sort(std::vector<int>& arr);
    
    // Вспомогательная функция для слияния двух отсортированных подмассивов
    void merge(std::vector<int>& arr, std::size_t left, std::size_t mid, std::size_t right);
    
    // Рекурсивная функция сортировки
    void merge_sort_recursive(std::vector<int>& arr, std::size_t left, std::size_t right);
}
