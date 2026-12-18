# DX12 Homework (Parts 1–3)

Минимальная реализация домашнего задания на C++17 и DirectX 12 (Windows SDK).

## Что реализовано
- **Part 1:**
  - `Window` — класс окна, оконная процедура и цикл обработки сообщений.
  - `InputDevice` — обработка клавиатуры и мыши (`WASD`/стрелки вращают куб, `ESC` закрывает окно).
- **Part 2:**
  - `Timer` — таймер на базе `QueryPerformanceCounter`.
  - `Framework` — инициализация `ID3D12Device`, `IDXGISwapChain3`, `RTV`, `DSV`, командного списка и очистка бэк-буфера.
- **Part 3:**
  - `shaders/shaders.hlsl` — вершинный и пиксельный шейдеры с освещением по Фонгу.
  - Константный буфер (`ConstantBufferData`), `RootSignature`, `PSO` и отрисовка сгенерированного куба.

## Сборка (CMake + Visual Studio)
```bash
cmake -B build
cmake --build build --config Debug
```
Исполняемый файл появится в `build/Debug/DX12Homework.exe` (файл `shaders.hlsl` копируется рядом автоматически).
