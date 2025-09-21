@echo off
echo Installing dependencies and building merge sort project
echo.

echo Installing OpenCL via vcpkg...
vcpkg install opencl

echo.

echo Integrating vcpkg with Visual Studio...
vcpkg integrate install

echo.
echo Configuring CMake...
cmake -S . -B build -DENABLE_OPENCL=ON -DENABLE_OPENMP=ON

if %ERRORLEVEL% neq 0 (
    echo CMake configuration error!
    pause
    exit /b 1
)

echo.
echo Building project...
cmake --build build --config Release

if %ERRORLEVEL% neq 0 (
    echo Build error!
    pause
    exit /b 1
)

echo.
echo Build completed successfully!
echo Executable: build\app\Release\merge_sort_benchmark.exe
echo.
pause
