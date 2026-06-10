# Задание 3. Медиапроигрыватель (Qt Quick / QML, C++)

Кроссплатформенное приложение-медиаплеер на C++ и Qt Quick/QML. Вариант **8**.
Бизнес-логика (БД, модель, воспроизведение) — на C++; интерфейс — на QML.

## Возможности

- **Просмотр списка аудиофайлов** из выбранной папки (сканирование `QDir`).
- **Воспроизведение / пауза / стоп / перемотка** (`QtMultimedia`: `QMediaPlayer` + `QAudioOutput`).
- **Плейлист** и раздел **«Избранное»**, переключение треков (далее/назад).
- **Хранение** треков и избранного в **SQLite** (`QtSql`).
- **Локализация ru / en / be** (Qt Linguist, `.ts` → `.qm`, переключение в рантайме `retranslate()`).
- **Анимации** интерфейса (появление элементов списка, пульсация обложки при воспроизведении).
- **Адаптивная вёрстка**: боковое меню `NavigationRail`-стиля на широких экранах, нижний `TabBar` — на узких.
- Обработка ошибок воспроизведения с выводом в консоль (`qWarning`) и уведомлением в UI.

## Архитектура (взаимодействие C++ ↔ QML)

| C++ | Назначение |
|-----|-----------|
| `DatabaseManager` | SQLite: таблица `tracks`, избранное |
| `PlaylistModel` (`QAbstractListModel`) | список треков для `ListView`, сканирование папки |
| `MediaController` | обёртка над `QMediaPlayer`/`QAudioOutput` |
| `SettingsManager` (`QSettings`) | папка, громкость, язык |
| `LanguageController` | переключение языка в рантайме |

Объекты передаются в QML как context properties (`library`, `favorites`, `media`, `appSettings`, `lang`).

## Сборка (Qt Creator)

1. Открыть `CMakeLists.txt` в **Qt Creator** (комплект **Desktop Qt 6.x MinGW**).
2. Собрать и запустить (`Ctrl+R`). Нажать **📂**, выбрать папку с аудиофайлами.

Требуются модули Qt: **Quick, Quick Controls 2, Multimedia, Sql, QuickTest, Test, Linguist Tools**
(если Multimedia не установлен — добавить через Qt Maintenance Tool).

Из командной строки (MinGW-окружение Qt):

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/Qt/6.10.3/mingw_64
cmake --build build
```

> Локально доступна сборка под **Windows Desktop**. Android/WebAssembly требуют установки
> компонентов «Qt for Android» (+NDK) и «Qt for WebAssembly» (+Emscripten) — выполняется в CI.

## Тесты

```bash
ctest --test-dir build --output-on-failure
```

- **Модульные** (`tests/tst_database.cpp`) — операции SQLite (добавление, избранное, удаление, дубликаты).
- **Интеграционные** (`tests/tst_playlist.cpp`) — модель + БД + сканирование папки.
- **UI** (`tests/tst_basic.qml` + Qt Quick Test) — проверки QML-движка и свойств элементов.
