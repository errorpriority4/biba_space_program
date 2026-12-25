<div align="center">

<img src="docs/logo.png" alt="Biba Space Program logo" width="128">

# 🚀 Biba Space Program

**A tiny raylib N‑body space sandbox written in C++.**

![Версия](https://img.shields.io/badge/version-0.1.0-blue)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=c%2B%2B&logoColor=white)
![raylib](https://img.shields.io/badge/raylib-5.x-black)
![Платформы](https://img.shields.io/badge/platforms-Windows%20%7C%20Linux-6f42c1)
![Лицензия](https://img.shields.io/badge/license-GPL--3.0-success)

Смотри на планеты, крути время, летай камерой.

<img src="docs/screenshot.png" alt="Screenshot" width="720">

</div>

---

## ✨ Что это такое

Biba Space Program — маленькая 3D‑песочница на [raylib](https://www.raylib.com/):
планеты движутся по‑настоящему — по закону всемирного тяготения
Ньютона — и оставляют за собой светящиеся следы. Камера летает в
свободном режиме, время можно ускорять и замедлять, а в
углу экрана рисуется отладочная информация.

## 🎮 Управление

| Клавиша | Действие |
| --- | --- |
| `W` `A` `S` `D` | движение камеры |
| `Shift` / `Ctrl` | вверх / вниз |
| `↑` `↓` `←` `→` | поворот камеры |
| Колесо мыши | масштаб (логарифмический зум) |
| `1` / `2` / `3` | замедлить / ускорить / сбросить время |
| `Esc` | выход |

## 🔧 Сборка

Нужны: **CMake ≥ 3.16**, компилятор с поддержкой **C++17** и (на Linux)
заголовки X11/GL. raylib подтягивается автоматически через CMake
`FetchContent`, если не установлен в системе.

### Linux

```bash
sudo apt install build-essential cmake git \
    libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev \
    libgl1-mesa-dev libasound2-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
# запуск (игра ищет ассеты относительно scripts/)
cmake --build build --target run
```

Готовый бинарник: `build/bin/biba_space_program`.

### Windows (MSVC)

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -A x64
cmake --build build --config Release
```

Готовый бинарник: `build\bin\Release\biba_space_program.exe`.
Запускать из папки `scripts\` (иначе не найдутся `textures/` и `music/`):

```powershell
cd scripts
..\build\bin\Release\biba_space_program.exe
```

### Важная особенность ассетов

`main()` начинается с `ChangeDirectory("..")` — игра считает текущей папкой
ту, где лежат `textures/`, `music/` и `LOGS.txt`, то есть корень
репозитория. Поэтому запускать исполняемый файл нужно **из каталога
`scripts/`**. Цель `run` в CMake (см. выше) делает это за вас.

## 🗂 Структура проекта

```
.
├── scripts/            исходники игры
│   ├── render.cpp             точка входа, окно, камера, рендер
│   ├── planet_hub.cpp         список планет и отрисовка объектов
│   ├── gravity_and_move.cpp   гравитация и интеграция движения
│   ├── planet_mesh.cpp        текстуры и отладочный ASCII‑дамп
│   ├── audio.cpp              музыка через raylib audio
│   ├── parser.cpp             задел под JSON‑парсер (nlohmann/json)
│   ├── thingies.h             общие структуры и объявления модулей
│   └── json.hpp               nlohmann/json (single header)
├── textures/           текстуры (логотип, небо, иконки)
├── music/              музыкальное сопровождение
├── docs/               скриншот и логотип для README
├── CMakeLists.txt      кросс‑платформенная сборка
├── LOGS.txt            лог‑файл запусков
└── LICENSE             GPL‑3.0
```

## 🧠 Как работает физика

Для каждой пары планет считается сила притяжения

```
F = G * (m1 * m2) / r^2
```

ускорение `a = F / m` добавляется к скорости, а скорость — к позиции:
простая явная схема Эйлера с шагом `dt * timewarp`. Следы планет
накапливаются в `std::deque` и обрезаются до `max_trail_length`
(≈ 4.5·10⁸ в мировых единицах).

## 🗺 Дорожная карта

- [x] Гравитация и движение планет
- [x] Свободная камера и зум
- [x] Ускорение/замедление времени
- [x] Музыка
- [x] Кросс‑платформенная сборка через CMake + CI
- [ ] Парсер систем (JSON) из `parser.cpp`
- [ ] Сохранение и загрузка симуляций
- [ ] Гравитационная визуализация (halo у звёзд)

## 🤝 Как помочь

1. Форкни репозиторий.
2. Создай ветку: `git checkout -b feature/awesome`.
3. Сделай коммиты и отправь ветку на GitHub.
4. Открой Pull Request — и спасибо!

## 📄 Лицензия

GPL‑3.0. Подробности — в файле [LICENSE](LICENSE).
