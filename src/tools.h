#pragma once
#include <QString>
#include <QStringList>
#include <QtGlobal>
namespace clockcore {
// Milliseconds supplied by a monotonic clock; injectable for deterministic tests.
class Stopwatch {
public:
 void start(qint64 now); void pause(qint64 now); void reset(); qint64 elapsed(qint64 now) const; bool running() const { return active; }
private: qint64 accumulated=0, started=0; bool active=false;
};
class Countdown {
public:
 void start(qint64 now); void pause(qint64 now); void reset(qint64 duration); qint64 remaining(qint64 now) const; bool running(qint64 now) const; bool finished(qint64 now) const;
private: qint64 left=0, started=0; bool active=false, configured=false;
};
// Nonnegative arbitrary precision numbers represented as decimal strings.
struct Conversion { QStringList values; QString error; };
Conversion convert(const QString &input, int source);
}
