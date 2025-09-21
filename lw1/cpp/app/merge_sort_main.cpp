#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <limits>
#include <string>
#include "../common/merge_sort_common.hpp"
#include "../merge_sort_single/single.hpp"
#include "../merge_sort_parallel/parallel.hpp"
#include <windows.h>
#ifdef ENABLE_OPENMP
#include "../merge_sort_parallel_omp/omp_parallel.hpp"
#endif
#ifdef ENABLE_OPENCL
#include "../merge_sort_opencl/opencl_impl.hpp"
#endif

struct ResultRow {
    std::string config;
    std::string cpu_single;
    std::string cpu_parallel;
    std::string cpu_openmp;
    std::string gpu_opencl;
    std::string result_check;
};

int main() {
#ifdef _WIN32
    // Устанавливаем кодировку UTF-8 для корректного отображения русского текста
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    
    std::vector<std::pair<std::size_t, int>> configs = {
        {1000, 1},
        {10000, 2},
        {100000, 3},
        {1000000, 4}
    };
    std::vector<ResultRow> rows;

    for (std::size_t idx = 0; idx < configs.size(); ++idx) {
        std::size_t size = configs[idx].first;
        int seed = configs[idx].second;
        
        std::cout << "Testing with array size: " << size << std::endl;
        
        // Генерируем тестовый массив
        auto test_array = merge_sort_common::generate_random_array(size, seed);
        
        // Однопоточная сортировка
        auto single_array = merge_sort_common::copy_array(test_array);
        auto t1 = std::chrono::high_resolution_clock::now();
        merge_sort_single::merge_sort(single_array);
        double single_time = std::chrono::duration<double>(std::chrono::high_resolution_clock::now()-t1).count();
        bool single_sorted = merge_sort_common::is_sorted(single_array);

        // Многопоточная сортировка
        auto parallel_array = merge_sort_common::copy_array(test_array);
        auto t2 = std::chrono::high_resolution_clock::now();
        merge_sort_parallel::merge_sort_parallel(parallel_array);
        double parallel_time = std::chrono::duration<double>(std::chrono::high_resolution_clock::now()-t2).count();
        bool parallel_sorted = merge_sort_common::is_sorted(parallel_array);

        double openmp_time = 0.0; 
        bool openmp_available = false; 
        bool openmp_sorted = true;
        double gpu_time = 0.0; 
        bool gpu_ok = false; 
        bool gpu_sorted = true;

#ifdef ENABLE_OPENMP
        {
            auto omp_array = merge_sort_common::copy_array(test_array);
            auto t_omp = std::chrono::high_resolution_clock::now();
            merge_sort_parallel_omp::merge_sort_parallel_omp(omp_array);
            openmp_time = std::chrono::duration<double>(std::chrono::high_resolution_clock::now()-t_omp).count();
            openmp_sorted = merge_sort_common::is_sorted(omp_array);
            openmp_available = true;
        }
#endif

#ifdef ENABLE_OPENCL
        {
            auto gpu_array = merge_sort_common::copy_array(test_array);
            auto t3 = std::chrono::high_resolution_clock::now();
            gpu_ok = merge_sort_opencl::merge_sort_opencl(gpu_array);
            gpu_time = std::chrono::duration<double>(std::chrono::high_resolution_clock::now()-t3).count();
            if (gpu_ok) {
                gpu_sorted = merge_sort_common::is_sorted(gpu_array);
            } else {
                std::cerr << "OpenCL error: " << merge_sort_opencl::last_error() << "\n";
            }
        }
#endif

        // Проверяем корректность результатов
        bool check_parallel = single_sorted && parallel_sorted;
        bool check_openmp = (!openmp_available) || (openmp_sorted);
        bool check_gpu = (!gpu_ok) || (gpu_sorted);
        bool check = check_parallel && check_openmp && check_gpu;

        if (!single_sorted) {
            std::cerr << "[WARN] Single-threaded sort not working correctly\n";
        }
        if (!parallel_sorted) {
            std::cerr << "[WARN] Multi-threaded sort not working correctly\n";
        }
        if (openmp_available && !openmp_sorted) {
            std::cerr << "[WARN] OpenMP sort not working correctly\n";
        }
        if (gpu_ok && !gpu_sorted) {
            std::cerr << "[WARN] GPU sort not working correctly\n";
        }

        std::cout << "Completed (size=" << size << ")\n";
        
        std::ostringstream ssSingle, ssParallel, ssOmp, ssGpu;
        ssSingle << std::fixed << std::setprecision(6) << "OK" << " (" << std::setprecision(3) << single_time << "s)";
        ssParallel << std::fixed << std::setprecision(6) << "OK" << " (" << std::setprecision(3) << parallel_time << "s)";
        
        if (openmp_available)
            ssOmp << std::fixed << std::setprecision(6) << "OK" << " (" << std::setprecision(3) << openmp_time << "s)";
        else
            ssOmp << "N/A";
            
        if (gpu_ok)
            ssGpu << std::fixed << std::setprecision(6) << "OK" << " (" << std::setprecision(3) << gpu_time << "s)";
        else
            ssGpu << "N/A";

        std::ostringstream cfg;
        cfg << "size=" << size;
        ResultRow row;
        row.config = cfg.str();
        row.cpu_single = ssSingle.str();
        row.cpu_parallel = ssParallel.str();
        row.cpu_openmp = ssOmp.str();
        row.gpu_opencl = ssGpu.str();
        row.result_check = check ? "OK" : "FAIL";
        rows.push_back(row);
    }

    std::cout << "\nMerge Sort Benchmark Results:\n";
    std::cout << std::left << std::setw(25) << "Configuration" << std::setw(30) << "CPU Single" << std::setw(30) << "CPU Multi-threaded" << std::setw(30) << "CPU OpenMP" << std::setw(30) << "GPU OpenCL" << "Check" << "\n";
    for (const auto &r : rows) {
        std::cout << std::left << std::setw(25) << r.config << std::setw(30) << r.cpu_single << std::setw(30) << r.cpu_parallel << std::setw(30) << r.cpu_openmp << std::setw(30) << r.gpu_opencl << r.result_check << "\n";
    }
    std::cout << "\n";
}
