cmake_minimum_required(VERSION 3.21)

project(MediaPlayer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Core Gui Qml Quick QuickControls2 Multimedia Sql Test QuickTest LinguistTools)

qt_standard_project_setup(REQUIRES 6.5)
qt_policy(SET QTP0004 NEW) # авто-qmldir для подкаталога qml/

# Ядро (БД + модель плейлиста) — переиспользуется приложением и тестами.
qt_add_library(mp_core STATIC
    src/databasemanager.cpp
    src/playlistmodel.cpp
)
target_include_directories(mp_core PUBLIC src)
target_link_libraries(mp_core PUBLIC Qt6::Core Qt6::Sql)

qt_add_executable(appMediaPlayer
    src/main.cpp
    src/mediacontroller.cpp
    src/languagecontroller.cpp
    src/settingsmanager.h # header-only QObject — для AUTOMOC
)
target_link_libraries(appMediaPlayer PRIVATE
    mp_core
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Multimedia
    Qt6::Qml
    Qt6::Gui
)

qt_add_qml_module(appMediaPlayer
    URI MediaPlayer
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/PlayerBar.qml
        qml/TrackListView.qml
)

# Локализация (Qt Linguist): .ts -> .qm, встраивается в ресурсы под /i18n.
qt_add_translations(appMediaPlayer
    TS_FILES
        i18n/app_ru.ts
        i18n/app_be.ts
    RESOURCE_PREFIX "/i18n"
)

enable_testing()
add_subdirectory(tests)
