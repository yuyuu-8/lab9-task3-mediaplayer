import QtQuick
import QtTest

// UI-тесты на Qt Quick Test: проверяют работу QML-движка и свойств элементов.
TestCase {
    name: "BasicQmlUi"

    function test_arithmetic() {
        compare(2 + 3, 5)
    }

    function test_string_concat() {
        compare("Media" + " Player", "Media Player")
    }

    Rectangle {
        id: rect
        width: 50
        height: 20
    }

    function test_property_binding() {
        verify(rect.width === 50)
        rect.width = 80
        compare(rect.width, 80)
    }
}
