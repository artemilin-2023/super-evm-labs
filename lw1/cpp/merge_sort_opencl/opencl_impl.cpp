#include "opencl_impl.hpp"
#define CL_HPP_TARGET_OPENCL_VERSION 200
#include <CL/opencl.hpp>
#include <iostream>
#include <sstream>
#include <mutex>
#include <algorithm>
#include <cstring>

namespace merge_sort_opencl {
    namespace {
        std::string g_last_error;
        std::mutex g_err_mutex;
        
        const char* kernelSrc = R"CLC(
        // Локальная сортировка блока (используем простую сортировку вставками)
        __kernel void local_sort(__global int* data, int n) {
            int i = get_global_id(0);
            int block_size = 256;
            int start = i * block_size;
            int end = (start + block_size < n) ? start + block_size : n;
            
            if (start >= n) return;
            
            // Сортировка вставками для блока
            for (int j = start + 1; j < end; j++) {
                int key = data[j];
                int k = j - 1;
                while (k >= start && data[k] > key) {
                    data[k + 1] = data[k];
                    k--;
                }
                data[k + 1] = key;
            }
        }

        // Параллельное слияние двух отсортированных блоков
        __kernel void merge_pass(
            __global int* input,
            __global int* output,
            int width,   // ширина блока для merge
            int n        // размер массива
        ) {
            int gid = get_global_id(0);
            int start = gid * 2 * width;
            int mid = (start + width < n) ? start + width : n;
            int end = (start + 2 * width < n) ? start + 2 * width : n;
            
            if (start >= n) return;
            
            // Если у нас только один блок (нечетное количество), просто копируем
            if (mid >= n) {
                for (int i = start; i < n; i++) {
                    output[i] = input[i];
                }
                return;
            }
            
            int i = start;
            int j = mid;
            int k = start;
            
            // Слияние двух отсортированных блоков
            while (i < mid && j < end) {
                if (input[i] <= input[j]) {
                    output[k++] = input[i++];
                } else {
                    output[k++] = input[j++];
                }
            }
            
            // Дописываем оставшиеся элементы
            while (i < mid) {
                output[k++] = input[i++];
            }
            while (j < end) {
                output[k++] = input[j++];
            }
        }
        )CLC";
        
        void set_error(const std::string& msg) {
            std::lock_guard<std::mutex> lock(g_err_mutex);
            g_last_error = msg;
        }
    }
    
    const std::string& last_error() { 
        return g_last_error; 
    }
    
    bool merge_sort_opencl(std::vector<int>& arr) {
        if (arr.empty()) return true;
        
        try {
            // Получаем платформы OpenCL
            std::vector<cl::Platform> platforms;
            cl::Platform::get(&platforms);
            if (platforms.empty()) { 
                set_error("No OpenCL platforms found"); 
                return false; 
            }
            
            std::vector<cl::Device> devices;
            platforms[0].getDevices(CL_DEVICE_TYPE_GPU, &devices);
            if (devices.empty()) { 
                set_error("No GPU devices found"); 
                return false; 
            }
            
            cl::Device device = devices[0];
            cl::Context context(device);
            cl::CommandQueue queue(context, device);
            
            // Создаем программу
            cl::Program::Sources sources;
            sources.push_back({kernelSrc, std::strlen(kernelSrc)});
            cl::Program program(context, sources);
            
            if (program.build({device}) != CL_SUCCESS) {
                std::string log = program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(device);
                set_error(std::string("Build error: ") + log);
                return false;
            }
            
            // Создаем ядра
            cl::Kernel local_sort_kernel(program, "local_sort");
            cl::Kernel merge_pass_kernel(program, "merge_pass");
            
            // Подготавливаем данные
            int n = static_cast<int>(arr.size());
            
            // Создаем буферы (нужны два для слияния)
            cl::Buffer input_buffer(context, CL_MEM_READ_WRITE, sizeof(int) * n);
            cl::Buffer output_buffer(context, CL_MEM_READ_WRITE, sizeof(int) * n);
            
            // Загружаем данные в input буфер
            queue.enqueueWriteBuffer(input_buffer, CL_TRUE, 0, sizeof(int) * n, arr.data());
            
            // Этап 1: Локальная сортировка блоков
            int block_size = 256;
            int num_blocks = (n + block_size - 1) / block_size;
            
            local_sort_kernel.setArg(0, input_buffer);
            local_sort_kernel.setArg(1, n);
            
            cl::NDRange local_sort_work_size(num_blocks);
            queue.enqueueNDRangeKernel(local_sort_kernel, cl::NullRange, local_sort_work_size);
            queue.finish();
            
            // Если массив меньше блока, он уже отсортирован
            if (n <= block_size) {
                queue.enqueueReadBuffer(input_buffer, CL_TRUE, 0, sizeof(int) * n, arr.data());
                return true;
            }
            
            // Этап 2: Итеративное слияние блоков
            int width = block_size;
            bool use_input_as_source = true;
            
            while (width < n) {
                cl::Buffer* source = use_input_as_source ? &input_buffer : &output_buffer;
                cl::Buffer* dest = use_input_as_source ? &output_buffer : &input_buffer;
                
                int num_merges = (n + 2 * width - 1) / (2 * width);
                
                merge_pass_kernel.setArg(0, *source);
                merge_pass_kernel.setArg(1, *dest);
                merge_pass_kernel.setArg(2, width);
                merge_pass_kernel.setArg(3, n);
                
                cl::NDRange merge_work_size(num_merges);
                queue.enqueueNDRangeKernel(merge_pass_kernel, cl::NullRange, merge_work_size);
                queue.finish();
                
                width *= 2;
                use_input_as_source = !use_input_as_source;
            }
            
            // Читаем результат из финального буфера
            // После последней итерации use_input_as_source указывает на источник следующей итерации,
            // поэтому финальный результат находится в противоположном буфере
            cl::Buffer* final_buffer = use_input_as_source ? &input_buffer : &output_buffer;
            queue.enqueueReadBuffer(*final_buffer, CL_TRUE, 0, sizeof(int) * n, arr.data());
            
            return true;
        } catch (const std::exception& e) {
            set_error(std::string("Error: ") + e.what());
            return false;
        } catch (...) {
            set_error("Unknown error occurred");
            return false;
        }
    }
}
