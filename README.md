# Лабораторные работы по C++

| № | Каталог | Вариант |
| --- | --- | --- |
| 1 | EnvironmentTest | 1 — информация о сборке |
| 2 | BasicUT | 1 — конвертер массы |
| 3 | Benchmark | 1 — квадратичные сортировки |

Стандарт языка — C++17. Требуются компилятор C++ и CMake 3.20 или новее. Сторонние библиотеки не нужны.

## Сборка

Команды PowerShell из корня проекта для Visual Studio 2026:

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Для Visual Studio 2022 используется генератор `Visual Studio 17 2022`.
Каждая работа также поддерживает отдельную сборку: например, `cmake -S BasicUT -B BasicUT/build`.

## Примеры запуска

```powershell
.\build\EnvironmentTest\Debug\EnvironmentTest.exe
.\build\BasicUT\Debug\BasicUT.exe --mode mass --in 2 --ct 4
.\build\BasicUT\Debug\BasicUTRunner.exe
.\build\Benchmark\Release\Benchmark.exe --output Benchmark/results/release.csv
```

Типы преобразования массы: 0 — мг→г, 1 — г→кг, 2 — кг→т, 3 — т→кг, 4 — фунты→кг.
По умолчанию BasicUT использует режим преобразования длины.

## Отчёты и результаты

Отчёты находятся в `EnvironmentTest/report.md`, `BasicUT/report.md` и `Benchmark/report.md`.
Вывод запусков и CSV с измерениями хранятся в `results` соответствующей работы.
Общие результаты CTest находятся в корневом `results`.
