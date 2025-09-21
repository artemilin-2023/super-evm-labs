#!/bin/bash
echo "Установка зависимостей и сборка проекта сортировки слиянием"
echo

echo "Установка OpenCL через vcpkg..."
vcpkg install opencl

echo
echo "Установка OpenMP через vcpkg..."
vcpkg install openmp

echo
echo "Интеграция vcpkg с системой сборки..."
vcpkg integrate install

echo
echo "Конфигурация CMake..."
cmake -S . -B build -DENABLE_OPENCL=ON -DENABLE_OPENMP=ON

if [ $? -ne 0 ]; then
    echo "Ошибка конфигурации CMake!"
    exit 1
fi

echo
echo "Сборка проекта..."
cmake --build build --config Release

if [ $? -ne 0 ]; then
    echo "Ошибка сборки!"
    exit 1
fi

echo
echo "Сборка завершена успешно!"
echo "Исполняемый файл: build/app/Release/merge_sort_benchmark"
echo
