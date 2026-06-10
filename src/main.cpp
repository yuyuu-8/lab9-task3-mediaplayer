#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStandardPaths>

#include "databasemanager.h"
#include "languagecontroller.h"
#include "mediacontroller.h"
#include "playlistmodel.h"
#include "settingsmanager.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    QGuiApplication::setOrganizationName(QStringLiteral("stepuk"));
    QGuiApplication::setApplicationName(QStringLiteral("MediaPlayer"));

    SettingsManager settings;

    DatabaseManager db;
    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    db.open(dataDir + QStringLiteral("/mediaplayer.db"));

    PlaylistModel library(&db, /*favoritesOnly*/ false);
    PlaylistModel favorites(&db, /*favoritesOnly*/ true);
    QObject::connect(&db, &DatabaseManager::changed, &library, &PlaylistModel::reload);
    QObject::connect(&db, &DatabaseManager::changed, &favorites, &PlaylistModel::reload);

    MediaController media;
    media.setVolume(settings.volume());

    QQmlApplicationEngine engine;
    LanguageController lang(&engine);
    lang.setLanguage(settings.language());

    QQmlContext *ctx = engine.rootContext();
    ctx->setContextProperty(QStringLiteral("library"), &library);
    ctx->setContextProperty(QStringLiteral("favorites"), &favorites);
    ctx->setContextProperty(QStringLiteral("media"), &media);
    ctx->setContextProperty(QStringLiteral("appSettings"), &settings);
    ctx->setContextProperty(QStringLiteral("lang"), &lang);

    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
        []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

    engine.loadFromModule("MediaPlayer", "Main");

    return app.exec();
}
