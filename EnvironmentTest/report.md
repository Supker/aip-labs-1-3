# Лабораторная работа №1

## Настройка окружения и информация о сборке



Вариант: 1

Исходное задание: [dd-thomas/aip](https://github.com/dd-thomas/aip/tree/83b206ef453d776fad2977f822af338df34a425f/EnvironmentTest).


## Цель

Проверить инструменты C++, собрать приложение средствами CMake и определить параметры сборки.

## Выполненная работа

1. В main.cpp сохранена строка EnvironmentTest OK и добавлен вывод компилятора, стандарта C++, конфигурации и разрядности.

2. В CMakeLists.txt задан C++17. Для MSVC включён /Zc:__cplusplus, иначе макрос __cplusplus может показывать старое значение.

3. Debug определяется отсутствием NDEBUG, Release — наличием NDEBUG. Размер указателя умножается на 8 для получения разрядности.

4. Проект собран из терминала в Debug и Release. Каталоги сборки исключены через .gitignore.

## Сборка и запуск

Команды выполняются из корня проекта. Сборка каждой работы отдельно также поддерживается её CMakeLists.txt.


```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Debug
cmake --build build --config Release
ctest --test-dir build -C Debug --output-on-failure
ctest --test-dir build -C Release --output-on-failure
```

Путь программы: `build/EnvironmentTest/Debug/EnvironmentTest.exe`. Для Release меняется одноимённый каталог.

Первые три работы не требуют сторонних библиотек.

## Проверка

### Debug


```text
$ .\build\EnvironmentTest\Debug\EnvironmentTest.exe
EnvironmentTest OK
Compiler: MSVC 1952
C++ standard: 201703
Build: Debug
Platform: 64 bit

Exit code: 0
```

### Release


```text
$ .\build\EnvironmentTest\Release\EnvironmentTest.exe
EnvironmentTest OK
Compiler: MSVC 1952
C++ standard: 201703
Build: Release
Platform: 64 bit

Exit code: 0
```

### CTest

Проверка общей сборки: [Debug](../results/ctest-debug.txt), [Release](../results/ctest-release.txt).


## Ответы на контрольные вопросы

### 1. Чем редактор отличается от компилятора?

VS Code редактирует файлы и запускает инструменты. MSVC переводит исходный код в объектные файлы, затем линковщик собирает исполняемый файл.

### 2. Для чего нужен CMake?

Он читает CMakeLists.txt и создаёт файлы выбранной системы сборки. В этой работе используются проекты Visual Studio и MSBuild.

### 3. Чем Debug отличается от Release?

Debug сохраняет удобную отладочную информацию и обычно отключает оптимизацию. Release включает оптимизацию и определяет NDEBUG.

### 4. Почему важен /Zc:__cplusplus?

В MSVC этот параметр включает корректное значение макроса __cplusplus, соответствующее выбранному стандарту.

### 5. Зачем нужен .gitignore?

Он исключает создаваемые сборкой файлы и сторонний SDK из списка новых файлов Git. Уже отслеживаемые файлы автоматически не удаляет.

