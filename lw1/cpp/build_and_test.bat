@echo off
echo Building and testing merge sort
echo.

echo Compiling test with OpenCL support...
echo Trying to find OpenCL installation...

REM Try different common OpenCL paths
set OPENCL_INCLUDE=""
set OPENCL_LIB=""

REM Check for vcpkg OpenCL (most common on Windows)
if exist "C:\Program Files\vcpkg\installed\x64-windows\include\CL" (
    set OPENCL_INCLUDE=-I"C:\Program Files\vcpkg\installed\x64-windows\include"
    set OPENCL_LIB=-L"C:\Program Files\vcpkg\installed\x64-windows\lib" -lOpenCL
    echo Found vcpkg OpenCL
) else if exist "C:\Program Files (x86)\Intel\OpenCL SDK\include" (
    set OPENCL_INCLUDE=-I"C:\Program Files (x86)\Intel\OpenCL SDK\include"
    set OPENCL_LIB=-L"C:\Program Files (x86)\Intel\OpenCL SDK\lib\x64" -lOpenCL
    echo Found Intel OpenCL SDK
) else if exist "C:\Program Files\Intel\OpenCL SDK\include" (
    set OPENCL_INCLUDE=-I"C:\Program Files\Intel\OpenCL SDK\include"
    set OPENCL_LIB=-L"C:\Program Files\Intel\OpenCL SDK\lib\x64" -lOpenCL
    echo Found Intel OpenCL SDK
) else if exist "C:\Program Files (x86)\AMD APP SDK\include" (
    set OPENCL_INCLUDE=-I"C:\Program Files (x86)\AMD APP SDK\include"
    set OPENCL_LIB=-L"C:\Program Files (x86)\AMD APP SDK\lib\x86_64" -lOpenCL
    echo Found AMD OpenCL SDK
) else if exist "C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v*\include" (
    set OPENCL_INCLUDE=-I"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.0\include"
    set OPENCL_LIB=-L"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.0\lib\x64" -lOpenCL
    echo Found NVIDIA CUDA OpenCL
) else (
    echo OpenCL SDK not found! Please install OpenCL SDK or vcpkg
    echo Download from: https://software.intel.com/content/www/us/en/develop/tools/opencl-sdk.html
    echo Or install via vcpkg: vcpkg install opencl
    pause
    exit /b 1
)

g++ -std=c++17 -I. %OPENCL_INCLUDE% -O2 test_merge_sort.cpp common/merge_sort_common.cpp merge_sort_single/single.cpp merge_sort_parallel/parallel.cpp merge_sort_opencl/opencl_impl.cpp %OPENCL_LIB% -o test_merge_sort.exe

if %ERRORLEVEL% neq 0 (
    echo Compilation error!
    pause
    exit /b 1
)

echo.
echo Running test...
test_merge_sort.exe

echo.
echo Test completed!
pause
