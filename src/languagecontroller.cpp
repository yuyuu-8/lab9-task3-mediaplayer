#include "languagecontroller.h"

#include <QCoreApplication>
#include <QQmlApplicationEngine>
#include <QTranslator>

LanguageController::LanguageController(QQmlApplicationEngine *engine, QObject *parent)
    : QObject(parent), m_engine(engine) {}

void LanguageController::setLanguage(const QString &code) {
    if (m_translator) {
        QCoreApplication::removeTranslator(m_translator);
        delete m_translator;
        m_translator = nullptr;
    }

    // Для английского (язык исходных строк) перевод не нужен — показываем исходный текст.
    if (code != QLatin1String("en")) {
        m_translator = new QTranslator(this);
        if (m_translator->load(QStringLiteral("app_%1").arg(code), QStringLiteral(":/i18n"))) {
            QCoreApplication::installTranslator(m_translator);
        } else {
            qWarning() << "LanguageController: перевод не найден для" << code;
            delete m_translator;
            m_translator = nullptr;
        }
    }
    if (m_engine)
        m_engine->retranslate();
}
