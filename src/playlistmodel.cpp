#include "playlistmodel.h"

#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QUrl>

#include "databasemanager.h"

PlaylistModel::PlaylistModel(DatabaseManager *db, bool favoritesOnly, QObject *parent)
    : QAbstractListModel(parent), m_db(db), m_favoritesOnly(favoritesOnly) {
    reload();
}

int PlaylistModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid())
        return 0;
    return m_tracks.size();
}

QVariant PlaylistModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_tracks.size())
        return {};
    const Track &t = m_tracks.at(index.row());
    switch (role) {
    case IdRole:
        return t.id;
    case TitleRole:
        return t.title;
    case ArtistRole:
        return t.artist;
    case FilePathRole:
        return t.filePath;
    case FavoriteRole:
        return t.favorite;
    default:
        return {};
    }
}

QHash<int, QByteArray> PlaylistModel::roleNames() const {
    return {
        {IdRole, "trackId"},
        {TitleRole, "title"},
        {ArtistRole, "artist"},
        {FilePathRole, "filePath"},
        {FavoriteRole, "favorite"},
    };
}

void PlaylistModel::reload() {
    beginResetModel();
    m_tracks = m_db->tracks(m_favoritesOnly);
    endResetModel();
}

void PlaylistModel::toggleFavorite(int row) {
    if (row < 0 || row >= m_tracks.size())
        return;
    m_db->setFavorite(m_tracks.at(row).id, !m_tracks.at(row).favorite);
}

void PlaylistModel::remove(int row) {
    if (row < 0 || row >= m_tracks.size())
        return;
    m_db->removeTrack(m_tracks.at(row).id);
}

int PlaylistModel::scanFolder(const QString &folderUrl) {
    QString path = folderUrl;
    if (path.startsWith(QStringLiteral("file:")))
        path = QUrl(folderUrl).toLocalFile();

    QDir dir(path);
    if (!dir.exists()) {
        qWarning() << "PlaylistModel: папка не найдена:" << path;
        return 0;
    }
    const QStringList filters{"*.mp3", "*.wav", "*.flac", "*.ogg", "*.m4a", "*.aac"};
    int added = 0;
    const auto entries = dir.entryInfoList(filters, QDir::Files, QDir::Name);
    for (const QFileInfo &fi : entries) {
        Track t;
        t.title = fi.completeBaseName();
        t.artist = QStringLiteral("Unknown");
        t.filePath = fi.absoluteFilePath();
        if (m_db->addTrack(t) >= 0)
            ++added;
    }
    return added;
}

QVariantMap PlaylistModel::get(int row) const {
    QVariantMap map;
    if (row < 0 || row >= m_tracks.size())
        return map;
    const Track &t = m_tracks.at(row);
    map[QStringLiteral("id")] = t.id;
    map[QStringLiteral("title")] = t.title;
    map[QStringLiteral("artist")] = t.artist;
    map[QStringLiteral("filePath")] = t.filePath;
    map[QStringLiteral("favorite")] = t.favorite;
    return map;
}
