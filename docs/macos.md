# macOS

## Зависимости

Нужны инструменты разработчика Xcode с поддержкой C++17 и CMake 3.21+. Для установки CMake в примере используется [Homebrew](https://brew.sh/).

```sh
xcode-select --install
brew install cmake
```

CMake скачивает и собирает SFML 2.6.2. Для первой сборки нужен интернет.

## Сборка

Из корня репозитория:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DTTT_USE_SYSTEM_SFML=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Запуск

```sh
./build/tic-tac-toe
```

Левая кнопка мыши — ход, `R` или `Backspace` — новая партия, `Esc` — выход. Шрифт встроен в программу.
