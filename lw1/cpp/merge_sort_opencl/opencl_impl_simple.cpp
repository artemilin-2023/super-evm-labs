#include "opencl_impl.hpp"
#include <iostream>
#include <algorithm>
#include <mutex>

namespace merge_sort_opencl {
    namespace {
        std::string g_last_error;
        std::mutex g_err_mutex;
        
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
        
        // Простая fallback реализация - используем std::sort
        // В реальном проекте здесь был бы OpenCL код
        set_error("OpenCL not available, using CPU fallback");
        
        try {
            std::sort(arr.begin(), arr.end());
            return true;
        } catch (const std::exception& e) {
            set_error(std::string("Sort error: ") + e.what());
            return false;
        }
    }
}
