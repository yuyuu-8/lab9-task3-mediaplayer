#include <QtTest>

#include "databasemanager.h"

/** Модульные тесты слоя базы данных (SQLite, in-memory). */
class TestDatabase : public QObject {
    Q_OBJECT
private slots:
    void addAndList();
    void favoriteToggle();
    void removeTrack();
    void ignoresDuplicatePath();
};

void TestDatabase::addAndList() {
    DatabaseManager db;
    QVERIFY(db.open(QStringLiteral(":memory:")));
    Track t;
    t.title = QStringLiteral("A");
    t.artist = QStringLiteral("B");
    t.filePath = QStringLiteral("/music/a.mp3");
    QVERIFY(db.addTrack(t) > 0);

    const auto list = db.tracks();
    QCOMPARE(list.size(), 1);
    QCOMPARE(list.first().title, QStringLiteral("A"));
}

void TestDatabase::favoriteToggle() {
    DatabaseManager db;
    QVERIFY(db.open(QStringLiteral(":memory:")));
    Track t;
    t.filePath = QStringLiteral("/music/a.mp3");
    const int id = db.addTrack(t);

    QVERIFY(db.setFavorite(id, true));
    QCOMPARE(db.tracks(true).size(), 1);
    QVERIFY(db.setFavorite(id, false));
    QCOMPARE(db.tracks(true).size(), 0);
}

void TestDatabase::removeTrack() {
    DatabaseManager db;
    QVERIFY(db.open(QStringLiteral(":memory:")));
    Track t;
    t.filePath = QStringLiteral("/music/a.mp3");
    const int id = db.addTrack(t);

    QVERIFY(db.removeTrack(id));
    QCOMPARE(db.tracks().size(), 0);
}

void TestDatabase::ignoresDuplicatePath() {
    DatabaseManager db;
    QVERIFY(db.open(QStringLiteral(":memory:")));
    Track t;
    t.filePath = QStringLiteral("/music/a.mp3");
    db.addTrack(t);
    db.addTrack(t); // тот же filePath — не дублируется
    QCOMPARE(db.tracks().size(), 1);
}

QTEST_GUILESS_MAIN(TestDatabase)
#include "tst_database.moc"
