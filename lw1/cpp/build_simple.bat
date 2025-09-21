@echo off
echo Simple build without OpenCL
echo.

echo Configuring CMake without OpenCL...
cmake -S . -B build_simple -DENABLE_OPENCL=OFF -DENABLE_OPENMP=OFF

if %ERRORLEVEL% neq 0 (
    echo CMake configuration error!
    pause
    exit /b 1
)

echo.
echo Building project...
cmake --build build_simple --config Release

if %ERRORLEVEL% neq 0 (
    echo Build error!
    pause
    exit /b 1
)

echo.
echo Build completed successfully!
echo Executable: build_simple\app\Release\merge_sort_benchmark.exe
echo.
pause
