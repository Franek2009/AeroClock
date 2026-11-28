#include <QtTest>
#include "tools.h"
using namespace clockcore;
class ToolsTests: public QObject {
 Q_OBJECT
private slots:
 void converter(){ auto c=convert("18446744073709551616",1); QVERIFY(c.error.isEmpty()); QCOMPARE(c.values[2],"10000000000000000"); QCOMPARE(convert(c.values[2],2).values[1],"18446744073709551616"); QVERIFY(!convert("1010",4).error.isEmpty()); QVERIFY(!convert("123",0).error.isEmpty()); QCOMPARE(convert("1001 0000",4).values[1],"90"); }
 void independentOfWallClock(){Stopwatch s;Countdown t; qint64 monotonic=1000; qint64 wall=100000; s.start(monotonic);t.reset(5000);t.start(monotonic);wall-=99999999;Q_UNUSED(wall);monotonic+=3000;QCOMPARE(s.elapsed(monotonic),3000);QCOMPARE(t.remaining(monotonic),2000);}
 void longRun(){Stopwatch s;s.start(10);QCOMPARE(s.elapsed(10+90061000),90061000);s.pause(10+90061000);s.start(99999999);QCOMPARE(s.elapsed(100000999),90062000);s.reset();QVERIFY(!s.running());QCOMPARE(s.elapsed(123),0);}
 void timers(){Stopwatch s;s.start(100); QCOMPARE(s.elapsed(1100),1000);s.pause(1200);s.start(9000);QCOMPARE(s.elapsed(9100),1200);s.reset();QCOMPARE(s.elapsed(9999),0);Countdown t;t.reset(1000);t.start(100);t.pause(500);QCOMPARE(t.remaining(900),600);t.start(900);QVERIFY(!t.finished(1499));QVERIFY(t.finished(1500));t.reset(0);QVERIFY(!t.finished(9000));}
};
QTEST_APPLESS_MAIN(ToolsTests)
#include "tools_tests.moc"
