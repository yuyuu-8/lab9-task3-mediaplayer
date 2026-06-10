#pragma once

#include <QList>
#include <QObject>
#include <QString>

#include "track.h"

/**
 * Управление базой данных SQLite (таблица треков и «избранное»).
 * Хранение данных приложения согласно требованиям задания.
 */
class DatabaseManager : public QObject {
    Q_OBJECT
public:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager() override;

    /** Открыть БД по пути (или ":memory:" для тестов). */
    bool open(const QString &path);

    QList<Track> tracks(bool favoritesOnly = false) const;
    int addTrack(const Track &track); // id трека или -1 при ошибке
    bool removeTrack(int id);
    bool setFavorite(int id, bool favorite);

signals:
    void changed();

private:
    bool ensureSchema();
    QString m_connectionName;
};
