#!/bin/bash
echo "Сборка и тестирование сортировки слиянием"
echo

echo "Компиляция теста с поддержкой OpenCL..."
g++ -std=c++17 -I. -O2 test_merge_sort.cpp common/merge_sort_common.cpp merge_sort_single/single.cpp merge_sort_parallel/parallel.cpp merge_sort_opencl/opencl_impl.cpp -lOpenCL -o test_merge_sort

if [ $? -ne 0 ]; then
    echo "Ошибка компиляции!"
    exit 1
fi

echo "Запуск теста..."
./test_merge_sort

echo
echo "Тест завершен!"
