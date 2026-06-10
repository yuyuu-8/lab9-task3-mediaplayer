#include "mediacontroller.h"

#include <QAudioOutput>
#include <QDebug>
#include <QUrl>

MediaController::MediaController(QObject *parent) : QObject(parent) {
    m_audio = new QAudioOutput(this);
    m_player.setAudioOutput(m_audio);
    m_audio->setVolume(0.7);

    connect(&m_player, &QMediaPlayer::playbackStateChanged, this, &MediaController::playingChanged);
    connect(&m_player, &QMediaPlayer::positionChanged, this, &MediaController::positionChanged);
    connect(&m_player, &QMediaPlayer::durationChanged, this, &MediaController::durationChanged);
    connect(&m_player, &QMediaPlayer::errorOccurred, this,
            [this](QMediaPlayer::Error error, const QString &message) {
                if (error != QMediaPlayer::NoError) {
                    qWarning() << "MediaController: ошибка воспроизведения:" << message;
                    emit errorOccurred(message);
                }
            });
}

bool MediaController::playing() const {
    return m_player.playbackState() == QMediaPlayer::PlayingState;
}

qint64 MediaController::position() const { return m_player.position(); }
qint64 MediaController::duration() const { return m_player.duration(); }
qreal MediaController::volume() const { return m_audio->volume(); }

void MediaController::setVolume(qreal value) {
    m_audio->setVolume(value);
    emit volumeChanged();
}

bool MediaController::hasTrack() const { return !m_player.source().isEmpty(); }

void MediaController::playTrack(const QString &filePath, const QString &title, const QString &artist) {
    m_title = title;
    m_artist = artist;
    m_player.setSource(QUrl::fromLocalFile(filePath));
    m_player.play();
    emit currentChanged();
}

void MediaController::togglePlay() {
    if (playing())
        m_player.pause();
    else
        m_player.play();
}

void MediaController::stop() { m_player.stop(); }

void MediaController::seek(qint64 pos) { m_player.setPosition(pos); }
