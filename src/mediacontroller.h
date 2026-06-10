#pragma once

#include <QMediaPlayer>
#include <QObject>
#include <QString>

class QAudioOutput;

/**
 * Управление воспроизведением (QtMultimedia): play/pause/stop/seek, громкость,
 * текущий трек. Ошибки выводятся в консоль и передаются в QML сигналом.
 */
class MediaController : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool playing READ playing NOTIFY playingChanged)
    Q_PROPERTY(qint64 position READ position NOTIFY positionChanged)
    Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged)
    Q_PROPERTY(qreal volume READ volume WRITE setVolume NOTIFY volumeChanged)
    Q_PROPERTY(QString currentTitle READ currentTitle NOTIFY currentChanged)
    Q_PROPERTY(QString currentArtist READ currentArtist NOTIFY currentChanged)
    Q_PROPERTY(bool hasTrack READ hasTrack NOTIFY currentChanged)
public:
    explicit MediaController(QObject *parent = nullptr);

    bool playing() const;
    qint64 position() const;
    qint64 duration() const;
    qreal volume() const;
    void setVolume(qreal value);
    QString currentTitle() const { return m_title; }
    QString currentArtist() const { return m_artist; }
    bool hasTrack() const;

    Q_INVOKABLE void playTrack(const QString &filePath, const QString &title, const QString &artist);
    Q_INVOKABLE void togglePlay();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void seek(qint64 pos);

signals:
    void playingChanged();
    void positionChanged();
    void durationChanged();
    void volumeChanged();
    void currentChanged();
    void errorOccurred(const QString &message);

private:
    QMediaPlayer m_player;
    QAudioOutput *m_audio;
    QString m_title;
    QString m_artist;
};
