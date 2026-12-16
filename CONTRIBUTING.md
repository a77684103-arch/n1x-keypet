# Руководство для контрибьюторов / Contributing Guide

Спасибо за интерес к **n1x-keypet**! Ниже — короткая памятка, как устроена разработка и как проверить изменения перед Pull Request.

---

## Среда и быстрая проверка

### 1. Веб-панель и 3D-симулятор
```bash
npm install
npm run lint
npm start
```
Открой `http://localhost:3000` (панель управления) и `http://localhost:3000/simulator` (3D-симулятор) в Chrome или Edge.

### 2. C-симулятор (`pipsim`) и автопроверки
Если менялся код в `ui/` или `sim/`:
```bash
git submodule update --init --recursive
cmake -S sim -B build -G Ninja && cmake --build build
python3 sim/check.py
```
Для веб-сборки через Emscripten:
```bash
emcmake cmake -S sim -B build-web -G Ninja && cmake --build build-web
```

### 3. Прошивка ESP32-S3
При добавлении новых `ui/*.c` файлов обязательно укажи их в обоих списках:
- `sim/CMakeLists.txt` (`set(UI ...)`)
- `firmware/main/CMakeLists.txt` (`SRCS`)

Учитывай ограничения платы: избегай тяжёлых математических функций (`sinf`, `sqrtf`) в попиксельных циклах `face.c` и не выделяй крупные буферы во внутренней RAM без нужды.

---

## Оформление коммитов и PR

- Описывай суть изменений кратко и понятно (на русском или английском).
- Не коммить личные данные, файлы из `private/`, `node_modules/` или сборочные артефакты (`build/`, `firmware/build/`).
- Перед отправкой PR убедись, что `npm run lint` проходит без ошибок и симулятор запускается в браузере без ошибок в консоли.
