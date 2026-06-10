#pragma once

#include <QString>

/** Простая модель трека (значение). */
struct Track {
    int id = 0;
    QString title;
    QString artist;
    QString filePath;
    QString albumArt;
    bool favorite = false;
};
