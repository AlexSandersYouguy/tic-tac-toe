# Windows

## Зависимости

- Visual Studio 2022 с компонентом **Desktop development with C++**.
- CMake 3.21+, доступный в `PATH`.
- Интернет для скачивания SFML 2.6.2 при первой сборке.

SFML собирается из исходников тем же компилятором, что и игра.

## Сборка

В PowerShell из корня репозитория:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DTTT_USE_SYSTEM_SFML=OFF
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

## Запуск

```powershell
.\build\Release\tic-tac-toe.exe
```

Левая кнопка мыши — ход, `R` или `Backspace` — новая партия, `Esc` — выход. Шрифт встроен в программу.
