#pragma once

#include <QObject>
#include <QSettings>
#include <QString>

/** Хранение пользовательских настроек (QSettings): папка, громкость, язык. */
class SettingsManager : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString lastFolder READ lastFolder WRITE setLastFolder NOTIFY changed)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY changed)
    Q_PROPERTY(qreal volume READ volume WRITE setVolume NOTIFY changed)
public:
    explicit SettingsManager(QObject *parent = nullptr) : QObject(parent) {}

    QString lastFolder() const { return m_settings.value(QStringLiteral("lastFolder")).toString(); }
    void setLastFolder(const QString &value) {
        m_settings.setValue(QStringLiteral("lastFolder"), value);
        emit changed();
    }

    QString language() const { return m_settings.value(QStringLiteral("language"), QStringLiteral("ru")).toString(); }
    void setLanguage(const QString &value) {
        m_settings.setValue(QStringLiteral("language"), value);
        emit changed();
    }

    qreal volume() const { return m_settings.value(QStringLiteral("volume"), 0.7).toReal(); }
    void setVolume(qreal value) {
        m_settings.setValue(QStringLiteral("volume"), value);
        emit changed();
    }

signals:
    void changed();

private:
    QSettings m_settings;
};
