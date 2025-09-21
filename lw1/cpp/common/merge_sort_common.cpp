#include "merge_sort_common.hpp"
#include <random>
#include <iostream>
#include <iomanip>

namespace merge_sort_common {
    std::vector<int> generate_random_array(std::size_t size, int seed) {
        std::vector<int> arr(size);
        std::mt19937 gen(seed);
        std::uniform_int_distribution<int> dis(1, 1000);
        
        for (std::size_t i = 0; i < size; ++i) {
            arr[i] = dis(gen);
        }
        return arr;
    }
    
    bool is_sorted(const std::vector<int>& arr) {
        for (std::size_t i = 1; i < arr.size(); ++i) {
            if (arr[i] < arr[i-1]) {
                return false;
            }
        }
        return true;
    }
    
    std::vector<int> copy_array(const std::vector<int>& arr) {
        return std::vector<int>(arr);
    }
    
    void print_array(const std::vector<int>& arr, const std::string& prefix) {
        std::cout << prefix;
        for (std::size_t i = 0; i < std::min(arr.size(), static_cast<std::size_t>(20)); ++i) {
            std::cout << arr[i] << " ";
        }
        if (arr.size() > 20) {
            std::cout << "... (показано первых 20 элементов)";
        }
        std::cout << std::endl;
    }
}
