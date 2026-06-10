#pragma once

#include <QObject>
#include <QString>

class QQmlApplicationEngine;
class QTranslator;

/**
 * Переключение языка интерфейса в рантайме. Загружает .qm-перевод и вызывает
 * QQmlApplicationEngine::retranslate(), что переоценивает все qsTr() в QML.
 */
class LanguageController : public QObject {
    Q_OBJECT
public:
    explicit LanguageController(QQmlApplicationEngine *engine, QObject *parent = nullptr);

    Q_INVOKABLE void setLanguage(const QString &code); // "ru", "en", "be"

private:
    QQmlApplicationEngine *m_engine;
    QTranslator *m_translator = nullptr;
};
