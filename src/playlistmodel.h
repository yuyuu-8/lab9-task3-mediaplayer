#pragma once

#include <QAbstractListModel>
#include <QList>
#include <QVariantMap>

#include "track.h"

class DatabaseManager;

/**
 * Модель списка треков для QML ListView. Может показывать все треки или только
 * избранное. Сканирует папку на наличие аудиофайлов (QDir) и пишет их в БД.
 */
class PlaylistModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        TitleRole,
        ArtistRole,
        FilePathRole,
        FavoriteRole,
    };

    explicit PlaylistModel(DatabaseManager *db, bool favoritesOnly, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE int count() const { return m_tracks.size(); }
    Q_INVOKABLE void reload();
    Q_INVOKABLE void toggleFavorite(int row);
    Q_INVOKABLE void remove(int row);
    Q_INVOKABLE int scanFolder(const QString &folderUrl); // число добавленных
    Q_INVOKABLE QVariantMap get(int row) const;

private:
    DatabaseManager *m_db;
    bool m_favoritesOnly;
    QList<Track> m_tracks;
};
