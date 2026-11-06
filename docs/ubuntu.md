# Ubuntu

## Зависимости

Нужны компилятор с поддержкой C++17, CMake 3.21+ и графическое окружение для запуска.

```sh
sudo apt update
sudo apt install build-essential cmake libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev libfreetype-dev
```

В приведённом ниже варианте CMake скачивает и собирает SFML 2.6.2. Для первой сборки нужен интернет.

## Сборка

Из корня репозитория:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DTTT_USE_SYSTEM_SFML=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Если SFML 2.6 уже установлен, уберите `-DTTT_USE_SYSTEM_SFML=OFF`. Для запрета скачивания добавьте `-DTTT_FETCH_SFML=OFF`.

## Запуск

```sh
./build/tic-tac-toe
```

Левая кнопка мыши — ход, `R` или `Backspace` — новая партия, `Esc` — выход. Шрифт встроен в программу.
