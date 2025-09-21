#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cstddef>
#include <algorithm>
#include <windows.h>
#include "common/merge_sort_common.hpp"
#include "merge_sort_single/single.hpp"
#include "merge_sort_parallel/parallel.hpp"
#include "merge_sort_opencl/opencl_impl.hpp"

struct TestResult {
    std::size_t array_size;
    double single_time;
    double parallel_time;
    double opencl_time;
    bool single_sorted;
    bool parallel_sorted;
    bool opencl_sorted;
    bool opencl_available;
    bool results_match;
    double speedup_single_parallel;
    double speedup_single_opencl;
    double speedup_parallel_opencl;
};

TestResult run_test(std::size_t test_size) {
    TestResult result;
    result.array_size = test_size;
    
    std::cout << "\n=== Test with array size: " << test_size << " ===" << std::endl;
    
    auto test_array = merge_sort_common::generate_random_array(test_size, 42);
    
    std::cout << "First 10 elements: ";
    std::size_t display_count = (test_size < 10) ? test_size : 10;
    for (std::size_t i = 0; i < display_count; ++i) {
        std::cout << test_array[i] << " ";
    }
    std::cout << std::endl;
    
    // Single-threaded sort test
    auto single_array = merge_sort_common::copy_array(test_array);
    auto start = std::chrono::high_resolution_clock::now();
    merge_sort_single::merge_sort(single_array);
    auto end = std::chrono::high_resolution_clock::now();
    result.single_time = std::chrono::duration<double>(end - start).count();
    result.single_sorted = merge_sort_common::is_sorted(single_array);
    
    std::cout << "Single-threaded sort: ";
    std::cout << "Time: " << std::fixed << std::setprecision(6) << result.single_time << "s, ";
    std::cout << "Sorted: " << (result.single_sorted ? "YES" : "NO") << std::endl;
    
    // Multi-threaded sort test
    auto parallel_array = merge_sort_common::copy_array(test_array);
    start = std::chrono::high_resolution_clock::now();
    merge_sort_parallel::merge_sort_parallel(parallel_array);
    end = std::chrono::high_resolution_clock::now();
    result.parallel_time = std::chrono::duration<double>(end - start).count();
    result.parallel_sorted = merge_sort_common::is_sorted(parallel_array);
    
    std::cout << "Multi-threaded sort: ";
    std::cout << "Time: " << std::fixed << std::setprecision(6) << result.parallel_time << "s, ";
    std::cout << "Sorted: " << (result.parallel_sorted ? "YES" : "NO") << std::endl;
    
    // OpenCL sort test
    auto opencl_array = merge_sort_common::copy_array(test_array);
    result.opencl_available = true;
    start = std::chrono::high_resolution_clock::now();
    bool opencl_success = merge_sort_opencl::merge_sort_opencl(opencl_array);
    end = std::chrono::high_resolution_clock::now();
    result.opencl_time = std::chrono::duration<double>(end - start).count();
    
    if (opencl_success) {
        result.opencl_sorted = merge_sort_common::is_sorted(opencl_array);
        std::cout << "OpenCL sort: ";
        std::cout << "Time: " << std::fixed << std::setprecision(6) << result.opencl_time << "s, ";
        std::cout << "Sorted: " << (result.opencl_sorted ? "YES" : "NO") << std::endl;
    } else {
        result.opencl_available = false;
        result.opencl_sorted = false;
        result.opencl_time = 0.0;
        std::cout << "OpenCL sort: FAILED - " << merge_sort_opencl::last_error() << std::endl;
    }
    
    // Check that all results are the same
    result.results_match = true;
    
    // First check single vs parallel
    for (std::size_t i = 0; i < test_size; ++i) {
        if (single_array[i] != parallel_array[i]) {
            result.results_match = false;
            std::cout << "MISMATCH: Single vs Parallel at index " << i << std::endl;
            break;
        }
    }
    
    // Then check single vs opencl (if available)
    if (result.opencl_available && result.results_match) {
        for (std::size_t i = 0; i < test_size; ++i) {
            if (opencl_array[i] != single_array[i]) {
                result.results_match = false;
                std::cout << "MISMATCH: Single vs OpenCL at index " << i << std::endl;
                break;
            }
        }
    }
    
    std::cout << "Results match: " << (result.results_match ? "YES" : "NO") << std::endl;
    
    // Calculate speedups
    if (result.parallel_time > 0) {
        result.speedup_single_parallel = result.single_time / result.parallel_time;
        std::cout << "Speedup (Single vs Parallel): " << std::fixed << std::setprecision(2) << result.speedup_single_parallel << "x" << std::endl;
    } else {
        result.speedup_single_parallel = 0.0;
    }
    
    if (result.opencl_available && result.opencl_time > 0) {
        result.speedup_single_opencl = result.single_time / result.opencl_time;
        result.speedup_parallel_opencl = result.parallel_time / result.opencl_time;
        std::cout << "Speedup (Single vs OpenCL): " << std::fixed << std::setprecision(2) << result.speedup_single_opencl << "x" << std::endl;
        std::cout << "Speedup (Parallel vs OpenCL): " << std::fixed << std::setprecision(2) << result.speedup_parallel_opencl << "x" << std::endl;
    } else {
        result.speedup_single_opencl = 0.0;
        result.speedup_parallel_opencl = 0.0;
    }
    
    return result;
}

void print_summary(const std::vector<TestResult>& results) {
    std::cout << "\n" << std::string(100, '=') << std::endl;
    std::cout << "SUMMARY TABLE" << std::endl;
    std::cout << std::string(100, '=') << std::endl;
    
    std::cout << std::left << std::setw(12) << "Size" 
              << std::setw(12) << "Single (s)" 
              << std::setw(12) << "Multi (s)" 
              << std::setw(12) << "OpenCL (s)" 
              << std::setw(10) << "S vs M" 
              << std::setw(10) << "S vs O" 
              << std::setw(10) << "M vs O" 
              << std::setw(8) << "Match" 
              << std::endl;
    std::cout << std::string(100, '-') << std::endl;
    
    for (const auto& result : results) {
        std::cout << std::left << std::setw(12) << result.array_size
                  << std::setw(12) << std::fixed << std::setprecision(6) << result.single_time
                  << std::setw(12) << std::fixed << std::setprecision(6) << result.parallel_time;
        
        if (result.opencl_available) {
            std::cout << std::setw(12) << std::fixed << std::setprecision(6) << result.opencl_time;
        } else {
            std::cout << std::setw(12) << "FAILED";
        }
        
        std::cout << std::setw(10) << std::fixed << std::setprecision(2) << result.speedup_single_parallel;
        
        if (result.opencl_available) {
            std::cout << std::setw(10) << std::fixed << std::setprecision(2) << result.speedup_single_opencl
                      << std::setw(10) << std::fixed << std::setprecision(2) << result.speedup_parallel_opencl;
        } else {
            std::cout << std::setw(10) << "N/A"
                      << std::setw(10) << "N/A";
        }
        
        std::cout << std::setw(8) << (result.results_match ? "YES" : "NO")
                  << std::endl;
    }
}

int main() {
    std::cout << "Merge Sort Testing" << std::endl;
    std::cout << "Testing 5 different array sizes" << std::endl;
    
    // Test sizes: 1000, 10000, 100000, 1000000, 100000000
    std::vector<std::size_t> test_sizes = {1000, 10000, 100000, 1000000, 100000000};
    std::vector<TestResult> results;
    
    for (std::size_t size : test_sizes) {
        results.push_back(run_test(size));
    }
    
    print_summary(results);
    
    return 0;
}
