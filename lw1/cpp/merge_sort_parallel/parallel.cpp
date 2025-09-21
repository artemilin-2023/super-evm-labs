#include "parallel.hpp"
#include <thread>
#include <algorithm>

namespace merge_sort_parallel {
    void merge_sort_parallel(std::vector<int>& arr) {
        if (arr.size() <= 1) return;
        merge_sort_recursive_parallel(arr, 0, arr.size() - 1);
    }
    
    void merge(std::vector<int>& arr, std::size_t left, std::size_t mid, std::size_t right) {
        std::size_t n1 = mid - left + 1;
        std::size_t n2 = right - mid;
        
        // Создаем временные массивы
        std::vector<int> left_arr(n1);
        std::vector<int> right_arr(n2);
        
        // Копируем данные во временные массивы
        for (std::size_t i = 0; i < n1; ++i) {
            left_arr[i] = arr[left + i];
        }
        for (std::size_t j = 0; j < n2; ++j) {
            right_arr[j] = arr[mid + 1 + j];
        }
        
        // Сливаем временные массивы обратно в arr[left..right]
        std::size_t i = 0; // Индекс первого подмассива
        std::size_t j = 0; // Индекс второго подмассива
        std::size_t k = left; // Индекс сливаемого подмассива
        
        while (i < n1 && j < n2) {
            if (left_arr[i] <= right_arr[j]) {
                arr[k] = left_arr[i];
                ++i;
            } else {
                arr[k] = right_arr[j];
                ++j;
            }
            ++k;
        }
        
        // Копируем оставшиеся элементы left_arr[], если они есть
        while (i < n1) {
            arr[k] = left_arr[i];
            ++i;
            ++k;
        }
        
        // Копируем оставшиеся элементы right_arr[], если они есть
        while (j < n2) {
            arr[k] = right_arr[j];
            ++j;
            ++k;
        }
    }
    
    void merge_sort_recursive_parallel(std::vector<int>& arr, std::size_t left, std::size_t right, std::size_t depth) {
        if (left < right) {
            std::size_t mid = left + (right - left) / 2;
            
            // Определяем максимальную глубину рекурсии для многопоточности
            const std::size_t max_depth = std::thread::hardware_concurrency();
            
            if (depth < max_depth && (right - left) > 1000) {
                // Используем многопоточность для больших массивов
                std::thread left_thread(merge_sort_recursive_parallel, std::ref(arr), left, mid, depth + 1);
                std::thread right_thread(merge_sort_recursive_parallel, std::ref(arr), mid + 1, right, depth + 1);
                
                left_thread.join();
                right_thread.join();
            } else {
                // Используем однопоточную рекурсию для маленьких массивов или при достижении максимальной глубины
                merge_sort_recursive_parallel(arr, left, mid, depth + 1);
                merge_sort_recursive_parallel(arr, mid + 1, right, depth + 1);
            }
            
            // Сливаем отсортированные половины
            merge(arr, left, mid, right);
        }
    }
}
