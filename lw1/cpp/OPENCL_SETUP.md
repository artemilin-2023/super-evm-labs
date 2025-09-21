# Установка OpenCL через vcpkg

## Автоматическая установка и сборка

### Windows
```powershell
# Запустите автоматический скрипт
setup_and_build.bat
```

### Linux/macOS
```bash
# Сделайте скрипт исполняемым и запустите
chmod +x setup_and_build.sh
./setup_and_build.sh
```

## Ручная установка

### 1. Установка через vcpkg (Рекомендуется)

```powershell
# Установка OpenCL
vcpkg install opencl

# Установка OpenMP (опционально)
vcpkg install openmp

# Интеграция с системой сборки
vcpkg integrate install
```

### 2. Сборка проекта

```powershell
# Конфигурация CMake
cmake -S . -B build -DENABLE_OPENCL=ON -DENABLE_OPENMP=ON

# Сборка
cmake --build build --config Release
```

## Альтернативные способы установки OpenCL

### Intel OpenCL SDK (если vcpkg не работает)

**Скачать:** https://www.intel.com/content/www/us/en/developer/tools/opencl-sdk/overview.html

**Установка:**
1. Скачайте Intel OpenCL SDK
2. Запустите установщик
3. Установите в папку по умолчанию (обычно `C:\Program Files (x86)\Intel\OpenCL SDK\`)

### NVIDIA CUDA Toolkit (если у вас NVIDIA GPU)

**Скачать:** https://developer.nvidia.com/cuda-downloads

**Установка:**
1. Скачайте CUDA Toolkit для Windows
2. Установите с настройками по умолчанию
3. CUDA включает OpenCL поддержку

### AMD APP SDK (если у вас AMD GPU)

**Скачать:** https://www.amd.com/en/technologies/rocm

**Установка:**
1. Скачайте AMD ROCm или старый APP SDK
2. Установите SDK

## Проверка установки

После установки проверьте:

```powershell
# Проверка наличия OpenCL
dir "C:\Program Files (x86)\Intel\OpenCL SDK\include\CL" 2>nul || echo "OpenCL не найден"

# Или для NVIDIA
dir "C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\*\include\CL" 2>nul || echo "NVIDIA OpenCL не найден"
```

## Включение OpenCL в проекте

После установки OpenCL:

1. **Включите OpenCL в CMake:**
```powershell
cd lw1/cpp
cmake -S . -B build -DENABLE_OPENCL=ON
```

2. **Или отредактируйте CMakeLists.txt:**
```cmake
option(ENABLE_OPENCL "Build OpenCL implementation" ON)
```

3. **Соберите проект:**
```powershell
cmake --build build --config Release
```

## Альтернатива: Сборка без OpenCL

Если OpenCL не нужен, проект можно собрать без него:

```powershell
cd lw1/cpp
cmake -S . -B build -DENABLE_OPENCL=OFF -DENABLE_OPENMP=OFF
cmake --build build --config Release
```

## Устранение проблем

### Ошибка "OpenCL not found"
- Убедитесь, что OpenCL SDK установлен
- Проверьте переменные окружения
- Перезапустите командную строку после установки

### Ошибка "No GPU devices found"
- Обновите драйверы видеокарты
- Убедитесь, что OpenCL runtime установлен
- Попробуйте Intel OpenCL SDK (работает с любыми GPU)

### Ошибка компиляции OpenCL
- Проверьте пути к заголовочным файлам
- Убедитесь, что используется правильная архитектура (x64)
