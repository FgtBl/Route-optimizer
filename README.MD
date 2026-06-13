# Genetic Route Optimizer

## Описание проекта

Genetic Route Optimizer — программная система для решения задачи оптимизации маршрутов доставки на основе генетического алгоритма.

Проект предназначен для поиска оптимального маршрута транспортного средства с учётом:

* ограничений грузоподъёмности;
* временных окон обслуживания клиентов;
* минимизации длины маршрута;
* ускорения вычислений с использованием OpenCL.

Вычислительное ядро реализовано на языке C++, а взаимодействие с пользователем осуществляется через Python API.

---

## Основные возможности

* генетический алгоритм оптимизации маршрутов;
* поддержка временных окон (Time Windows);
* учёт грузоподъёмности транспортного средства;
* OpenCL-ускорение вычислений;
* Python API через pybind11;
* визуализация маршрутов на карте;
* построение графиков маршрута;
* модульное и интеграционное тестирование;
* Docker-контейнеризация.

---

## Архитектура проекта

```text
GeneticRouteOptimizer
│
├── cpp-core
│   ├── include
│   ├── src
│   ├── kernels
│   └── tests
│
├── python-api
│   ├── bindings
│   ├── route_optimizer
│   ├── tests
│
├── docker
│   ├── Dockerfile
│   └── docker-compose.yml
│
└── docs
```

---

## Используемые технологии

### Backend

* C++20
* OpenCL

### Python

* Python 3.13
* pybind11
* NumPy
* Matplotlib
* Folium

### Тестирование

* Google Test
* Pytest

### Контейнеризация

* Docker
* Docker Compose

---

## Генетический алгоритм

Алгоритм включает следующие этапы:

1. Генерация начальной популяции.
2. Вычисление функции приспособленности.
3. Селекция лучших особей.
4. Скрещивание.
5. Мутация.
6. Формирование нового поколения.
7. Повторение до достижения заданного количества поколений.
8. Выбор лучшего маршрута.

---

## Функция приспособленности

При вычислении качества решения учитываются:

* суммарная длина маршрута;
* превышение грузоподъёмности;
* нарушение временных окон.

Общая формула:

```text
Fitness =
Distance +
CapacityPenalty +
TimeWindowPenalty
```

Чем меньше значение функции, тем лучше маршрут.

---

## Требования

### Windows

* Visual Studio 2022
* CMake 3.20+
* Python 3.13+
* OpenCL SDK
* vcpkg

### Linux

* GCC 13+
* CMake 3.20+
* Python 3.12+
* OpenCL ICD Loader

---

## Сборка проекта

### Windows

```powershell
mkdir build
cd build

cmake .. ^
 -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake

cmake --build
```

---

## Сборка Docker

Из каталога docker:

```bash
docker compose build
```

Запуск контейнера:

```bash
docker compose run optimizer bash
```

---

## Запуск C++ версии

```bash
./route_optimizer
```

или

```powershell
route_optimizer.exe
```

Пример вывода:

```text
===== RESULT =====

Fitness: 5527460

Route:
3 4 1 0 2
```

---

## Использование Python API

```python
from route_optimizer import Optimizer
from route_optimizer_cpp import Client

clients = []

optimizer = Optimizer()

result = optimizer.native.solve(
    clients,
    1000
)

print(result.distance)
print(result.route)
```

---

## Запуск примера

```bash
python python-api/example.py
```

После выполнения будут созданы:

```text
optimized_route.html
```

и график маршрута.

---

## Визуализация

Проект поддерживает:

### Карты Folium

```python
visualizer.create_map(...)
```

Результат:

```text
optimized_route.html
```

### Графики маршрутов

```python
visualizer.create_plot(...)
```

---

## Тестирование

### Google Test
Запуск:

```bash
route_optimizer_tests.exe
```

### Pytest

Запуск всех тестов:

```bash
pytest python-api/tests
```

---

## Нагрузочные тесты

Поддерживаются сценарии:

* 10 клиентов;
* 50 клиентов;
* 100 клиентов;
* 250 клиентов;
* 500 клиентов;
* 1000 клиентов.

Пример запуска:

```bash
pytest python-api/tests/test_stress.py
```

---

## OpenCL

При наличии совместимого устройства вычисление функции приспособленности выполняется на GPU.

Проверка OpenCL:

```bash
opencl_info.exe
```

Пример:

```text
OpenCL available: 1
Platform: NVIDIA CUDA
Device: GeForce RTX
```

---

## Тестирование

В проекте реализовано:

| Тип тестов     | Количество |
| -------------- |------------|
| Google Test    | 22         |
| Pytest         | 19         |

Общее количество тестов: **44**.

---

## Автор

Проект разработан в рамках выполнения курсового проекта по дисциплине «Методы и технологии программирования».

**Студент:** Терехов Вадим Денисович  
**Группа:** 220032-11
**ВУЗ:** Тульский Государственный Университет 
**Год:** 2026

---
