# Быстрый старт - Сортировка слиянием

## 🚀 Автоматическая установка и сборка

### Windows
```powershell
# Перейдите в папку проекта
cd lw1/cpp

# Запустите автоматический скрипт
setup_and_build.bat
```

### Linux/macOS
```bash
# Перейдите в папку проекта
cd lw1/cpp

# Сделайте скрипт исполняемым и запустите
chmod +x setup_and_build.sh
./setup_and_build.sh
```

## 🔧 Ручная установка

### 1. Установите зависимости через vcpkg
```powershell
vcpkg install opencl openmp
vcpkg integrate install
```

### 2. Соберите проект
```powershell
cmake -S . -B build -DENABLE_OPENCL=ON -DENABLE_OPENMP=ON
cmake --build build --config Release
```

## ▶️ Запуск

### Основной бенчмарк
```powershell
# Windows
build\app\Release\merge_sort_benchmark.exe

# Linux/macOS
./build/app/Release/merge_sort_benchmark
```

### Простой тест
```powershell
# Windows
build_and_test.bat

# Linux/macOS
./build_and_test.sh
```

## 📊 Что тестируется

- **Однопоточная сортировка слиянием** - базовая реализация
- **Многопоточная сортировка** - с использованием std::thread
- **OpenMP сортировка** - с использованием OpenMP директив
- **GPU сортировка** - с использованием OpenCL (bitonic sort)

## 🎯 Размеры тестовых массивов

- 1,000 элементов
- 10,000 элементов
- 100,000 элементов
- 1,000,000 элементов

## ❗ Если что-то не работает

1. **OpenCL не найден** - см. `OPENCL_SETUP.md`
2. **Ошибка компиляции** - убедитесь, что vcpkg установлен
3. **GPU не работает** - обновите драйверы видеокарты

## 📁 Структура проекта

```
lw1/cpp/
├── common/                    # Общие функции
├── merge_sort_single/         # Однопоточная версия
├── merge_sort_parallel/       # Многопоточная версия
├── merge_sort_parallel_omp/   # OpenMP версия
├── merge_sort_opencl/         # GPU версия
├── app/                       # Главное приложение
├── setup_and_build.bat        # Автоматическая сборка (Windows)
├── setup_and_build.sh         # Автоматическая сборка (Linux/macOS)
└── README.md                  # Подробная документация
```
