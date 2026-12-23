# Проверка Git-репозиториев в CMake

Курсовая работа по программированию, 3 семестр. Вариант SEC3.

Программа ищет адреса Git-репозиториев в объявлениях `FetchContent_Declare` и сверяет их со списком из `allowed.txt`.

## Сборка и запуск

Из корня проекта (CMake 3.16+, C++17)

```sh
cmake -S . -B build
cmake --build build
./build/sec3
```

Для запуска на [примере](example/CMakeLists.txt) выбрать пункты 1 и 3, оба раза оставить путь пустым и нажать Enter. Затем выбрать пункт 4. Из трёх репозиториев в [списке](allowed.txt) нет только sockpp. Результат можно сохранить в `report.txt` через пункт 5.

## Тесты

```sh
cmake -S . -B build-tests -DBUILD_TESTING=ON
cmake --build build-tests --target sec3_tests
(cd build-tests && ctest --output-on-failure)
```
