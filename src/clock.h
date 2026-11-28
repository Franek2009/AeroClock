#pragma once
#include <QDateTime>
#include <QString>
#include <QTimeZone>
namespace clockcore {
enum class Mode { Binary, Decimal, Hexadecimal, Octal, Bcd };
QString format(const QTime &time, Mode mode, bool seconds = true);
QString formatDuration(qint64 milliseconds, Mode mode, bool roundUp = false);
QDateTime inZone(const QDateTime &instant, const QTimeZone &zone);
}
