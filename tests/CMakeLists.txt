# Тесты Задания 3

qt_add_executable(tst_database tst_database.cpp)
target_link_libraries(tst_database PRIVATE mp_core Qt6::Test Qt6::Sql Qt6::Core)
add_test(NAME tst_database COMMAND tst_database)

qt_add_executable(tst_playlist tst_playlist.cpp)
target_link_libraries(tst_playlist PRIVATE mp_core Qt6::Test Qt6::Sql Qt6::Core)
add_test(NAME tst_playlist COMMAND tst_playlist)

# UI-тесты на Qt Quick Test
qt_add_executable(tst_ui tst_ui.cpp)
target_link_libraries(tst_ui PRIVATE Qt6::QuickTest Qt6::Qml Qt6::Quick Qt6::Gui)
target_compile_definitions(tst_ui PRIVATE QUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME tst_ui COMMAND tst_ui)
