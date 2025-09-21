#pragma once
#include <vector>
#include <cstddef>
#include <string>

namespace merge_sort_common {
    // Генерирует массив случайных чисел для тестирования
    std::vector<int> generate_random_array(std::size_t size, int seed = 42);
    
    // Проверяет, отсортирован ли массив
    bool is_sorted(const std::vector<int>& arr);
    
    // Копирует массив
    std::vector<int> copy_array(const std::vector<int>& arr);
    
    // Выводит массив (для отладки)
    void print_array(const std::vector<int>& arr, const std::string& prefix = "");
}
