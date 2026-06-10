#include <QtTest>
#include <QFile>
#include <QTemporaryDir>

#include "databasemanager.h"
#include "playlistmodel.h"

/** Интеграционные тесты модели плейлиста (модель + БД + сканирование папки). */
class TestPlaylist : public QObject {
    Q_OBJECT
private slots:
    void rowCountReflectsDb();
    void toggleFavoriteUpdatesFavoritesModel();
    void removeUpdatesModel();
    void scanFolderAddsOnlyAudioFiles();
};

void TestPlaylist::rowCountReflectsDb() {
    DatabaseManager db;
    QVERIFY(db.open(QStringLiteral(":memory:")));
    PlaylistModel model(&db, false);
    QObject::connect(&db, &DatabaseManager::changed, &model, &PlaylistModel::reload);

    Track t;
    t.title = QStringLiteral("X");
    t.filePath = QStringLiteral("/a/x.mp3");
    db.addTrack(t);

    QCOMPARE(model.rowCount(), 1);
    QCOMPARE(model.data(model.index(0, 0), PlaylistModel::TitleRole).toString(), QStringLiteral("X"));
}

void TestPlaylist::toggleFavoriteUpdatesFavoritesModel() {
    DatabaseManager db;
    QVERIFY(db.open(QStringLiteral(":memory:")));
    PlaylistModel all(&db, false);
    PlaylistModel fav(&db, true);
    QObject::connect(&db, &DatabaseManager::changed, &all, &PlaylistModel::reload);
    QObject::connect(&db, &DatabaseManager::changed, &fav, &PlaylistModel::reload);

    Track t;
    t.filePath = QStringLiteral("/a/x.mp3");
    db.addTrack(t);
    QCOMPARE(fav.rowCount(), 0);

    all.toggleFavorite(0);
    QCOMPARE(fav.rowCount(), 1);
}

void TestPlaylist::removeUpdatesModel() {
    DatabaseManager db;
    QVERIFY(db.open(QStringLiteral(":memory:")));
    PlaylistModel model(&db, false);
    QObject::connect(&db, &DatabaseManager::changed, &model, &PlaylistModel::reload);

    Track t;
    t.filePath = QStringLiteral("/a/x.mp3");
    db.addTrack(t);
    QCOMPARE(model.rowCount(), 1);

    model.remove(0);
    QCOMPARE(model.rowCount(), 0);
}

void TestPlaylist::scanFolderAddsOnlyAudioFiles() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QFile mp3(dir.filePath(QStringLiteral("song.mp3")));
    QVERIFY(mp3.open(QIODevice::WriteOnly));
    mp3.write("data");
    mp3.close();
    QFile txt(dir.filePath(QStringLiteral("note.txt")));
    QVERIFY(txt.open(QIODevice::WriteOnly));
    txt.write("data");
    txt.close();

    DatabaseManager db;
    QVERIFY(db.open(QStringLiteral(":memory:")));
    PlaylistModel model(&db, false);
    QObject::connect(&db, &DatabaseManager::changed, &model, &PlaylistModel::reload);

    const int added = model.scanFolder(dir.path());
    QCOMPARE(added, 1); // только .mp3, .txt игнорируется
    QCOMPARE(model.rowCount(), 1);
}

QTEST_GUILESS_MAIN(TestPlaylist)
#include "tst_playlist.moc"
