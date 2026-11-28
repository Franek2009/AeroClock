#include "clock.h"
#include <QStringList>
namespace clockcore {
static QString encode(qint64 n, Mode mode, int index) {
    if (mode == Mode::Bcd) {
        QString result;
        const auto digits = QString::number(n).rightJustified(2, '0');
        for (auto c : digits) result += QString::number(c.digitValue(), 2).rightJustified(4, '0');
        return result;
    }
    const int base = mode == Mode::Binary ? 2 : mode == Mode::Hexadecimal ? 16 : mode == Mode::Octal ? 8 : 10;
    return QString::number(n, base).toUpper().rightJustified(mode == Mode::Binary ? (index == 0 ? 5 : 6) : 2, '0');
}
QString format(const QTime &time, Mode mode, bool seconds) {
    if (!time.isValid()) return {};
    QStringList parts {encode(time.hour(),mode,0),encode(time.minute(),mode,1)};
    if(seconds) parts << encode(time.second(),mode,2);
    return parts.join(':');
}
QString formatDuration(qint64 milliseconds, Mode mode, bool roundUp) {
    milliseconds = qMax<qint64>(0, milliseconds);
    const qint64 n = milliseconds / 1000 + (roundUp && milliseconds % 1000 ? 1 : 0);
    return QStringList{encode(n/3600,mode,0),encode(n/60%60,mode,1),encode(n%60,mode,2)}.join(':');
}
QDateTime inZone(const QDateTime &instant, const QTimeZone &zone) { return instant.toTimeZone(zone); }
}
