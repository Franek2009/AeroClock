#include <QtTest>
#include "clock.h"
class ClockTests : public QObject {
    Q_OBJECT
private slots:
    void formats_data() {
        QTest::addColumn<int>("mode"); QTest::addColumn<QString>("expected");
        QTest::newRow("binary") << 0 << "10111:111011:111010";
        QTest::newRow("decimal") << 1 << "23:59:58";
        QTest::newRow("hex") << 2 << "17:3B:3A";
        QTest::newRow("octal") << 3 << "27:73:72";
        QTest::newRow("bcd") << 4 << "00100011:01011001:01011000";
    }
    void formats() { QFETCH(int, mode); QFETCH(QString, expected); QCOMPARE(clockcore::format(QTime(23,59,58), static_cast<clockcore::Mode>(mode)),expected); }
    void zeroAndSeconds() { QCOMPARE(clockcore::format(QTime(0,0),clockcore::Mode::Binary,false), "00000:000000"); QVERIFY(clockcore::format(QTime(),clockcore::Mode::Decimal).isEmpty()); }
    void durations() {
        QCOMPARE(clockcore::formatDuration(90061000,clockcore::Mode::Decimal),"25:01:01");
        QCOMPARE(clockcore::formatDuration(1001,clockcore::Mode::Binary,true),"00000:000000:000010");
        QCOMPARE(clockcore::formatDuration(90061000,clockcore::Mode::Bcd),"00100101:00000001:00000001");
        QCOMPARE(clockcore::formatDuration(59000,clockcore::Mode::Hexadecimal),"00:00:3B");
        QCOMPARE(clockcore::formatDuration(59000,clockcore::Mode::Octal),"00:00:73");
    }
    void boundaries(){const QStringList zero={"00000:000000:000000","00:00:00","00:00:00","00:00:00","00000000:00000000:00000000"}; const QStringList maximum={"10111:111011:111011","23:59:59","17:3B:3B","27:73:73","00100011:01011001:01011001"}; for(int m=0;m<5;m++){auto mode=static_cast<clockcore::Mode>(m); QCOMPARE(clockcore::format(QTime(0,0,0),mode),zero[m]); QCOMPARE(clockcore::format(QTime(23,59,59),mode),maximum[m]); QCOMPARE(clockcore::formatDuration(-1,mode),clockcore::formatDuration(0,mode));} QCOMPARE(clockcore::formatDuration(3599999,clockcore::Mode::Decimal,true),"01:00:00");}
    void dstBothTransitions(){QTimeZone z("Europe/Warsaw");QVERIFY(z.isValid());auto at=[&](int month,int day,int hour,int minute){return clockcore::inZone(QDateTime(QDate(2024,month,day),QTime(hour,minute),QTimeZone::UTC),z);};QCOMPARE(at(3,31,0,59).time(),QTime(1,59));QCOMPARE(at(3,31,1,0).time(),QTime(3,0));QCOMPARE(at(10,27,0,59).time(),QTime(2,59));QCOMPARE(at(10,27,1,0).time(),QTime(2,0));QVERIFY(at(10,27,0,30).offsetFromUtc()!=at(10,27,1,30).offsetFromUtc());}
    void zones() { auto utc=QDateTime(QDate(2024,3,31),QTime(1,30),QTimeZone::UTC); auto warsaw=QTimeZone("Europe/Warsaw"); QVERIFY(warsaw.isValid()); QCOMPARE(clockcore::inZone(utc,warsaw).time(),QTime(3,30)); }
};
QTEST_APPLESS_MAIN(ClockTests)
#include "clock_tests.moc"
