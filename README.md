# Tic Tac Toe

Настольные крестики-нолики для двух игроков за одним компьютером. Написаны на C++17 с SFML 2.6, работают на Ubuntu, Windows и macOS.

## Структура

```text
src/core/             Игровая модель и правила
src/ui/               Отрисовка поля и определение клетки по координатам
src/app/              Окно, ввод и масштабирование
src/main.cpp          Точка входа
assets/fonts/         Шрифт Poppins и его лицензия
cmake/                Подключение SFML и встраивание шрифта
tests/                Тесты правил и координат кликов
docs/                 Зависимости, сборка и запуск для каждой ОС
.github/workflows/    CI для Ubuntu, Windows и macOS
```

Заголовки `.hpp` и исходники `.cpp` каждого модуля лежат рядом.

Инструкции: [Ubuntu](docs/ubuntu.md) · [Windows](docs/windows.md) · [macOS](docs/macos.md).
