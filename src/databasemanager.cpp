#include "databasemanager.h"

#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {
int g_counter = 0;
}

DatabaseManager::DatabaseManager(QObject *parent) : QObject(parent) {
    m_connectionName = QStringLiteral("mp_conn_%1").arg(++g_counter);
}

DatabaseManager::~DatabaseManager() {
    {
        QSqlDatabase db = QSqlDatabase::database(m_connectionName);
        if (db.isOpen())
            db.close();
    }
    QSqlDatabase::removeDatabase(m_connectionName);
}

bool DatabaseManager::open(const QString &path) {
    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    db.setDatabaseName(path);
    if (!db.open()) {
        qWarning() << "DatabaseManager: не удалось открыть БД:" << db.lastError().text();
        return false;
    }
    return ensureSchema();
}

bool DatabaseManager::ensureSchema() {
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    const bool ok = query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS tracks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "title TEXT, artist TEXT, filePath TEXT UNIQUE, albumArt TEXT, "
        "favorite INTEGER DEFAULT 0)"));
    if (!ok)
        qWarning() << "DatabaseManager: ошибка схемы:" << query.lastError().text();
    return ok;
}

QList<Track> DatabaseManager::tracks(bool favoritesOnly) const {
    QList<Track> result;
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    QString sql = QStringLiteral("SELECT id,title,artist,filePath,albumArt,favorite FROM tracks");
    if (favoritesOnly)
        sql += QStringLiteral(" WHERE favorite=1");
    sql += QStringLiteral(" ORDER BY id");

    if (!query.exec(sql)) {
        qWarning() << "DatabaseManager: ошибка запроса треков:" << query.lastError().text();
        return result;
    }
    while (query.next()) {
        Track t;
        t.id = query.value(0).toInt();
        t.title = query.value(1).toString();
        t.artist = query.value(2).toString();
        t.filePath = query.value(3).toString();
        t.albumArt = query.value(4).toString();
        t.favorite = query.value(5).toInt() != 0;
        result.append(t);
    }
    return result;
}

int DatabaseManager::addTrack(const Track &track) {
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    query.prepare(QStringLiteral(
        "INSERT OR IGNORE INTO tracks (title,artist,filePath,albumArt,favorite) "
        "VALUES (?,?,?,?,?)"));
    query.addBindValue(track.title);
    query.addBindValue(track.artist);
    query.addBindValue(track.filePath);
    query.addBindValue(track.albumArt);
    query.addBindValue(track.favorite ? 1 : 0);
    if (!query.exec()) {
        qWarning() << "DatabaseManager: ошибка добавления:" << query.lastError().text();
        return -1;
    }
    emit changed();
    if (query.numRowsAffected() > 0)
        return query.lastInsertId().toInt();

    // Трек с таким filePath уже существует — вернём его id.
    QSqlQuery sel(QSqlDatabase::database(m_connectionName));
    sel.prepare(QStringLiteral("SELECT id FROM tracks WHERE filePath=?"));
    sel.addBindValue(track.filePath);
    if (sel.exec() && sel.next())
        return sel.value(0).toInt();
    return -1;
}

bool DatabaseManager::removeTrack(int id) {
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    query.prepare(QStringLiteral("DELETE FROM tracks WHERE id=?"));
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "DatabaseManager: ошибка удаления:" << query.lastError().text();
        return false;
    }
    emit changed();
    return true;
}

bool DatabaseManager::setFavorite(int id, bool favorite) {
    QSqlQuery query(QSqlDatabase::database(m_connectionName));
    query.prepare(QStringLiteral("UPDATE tracks SET favorite=? WHERE id=?"));
    query.addBindValue(favorite ? 1 : 0);
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "DatabaseManager: ошибка обновления:" << query.lastError().text();
        return false;
    }
    emit changed();
    return true;
}
