#include <QtTest>
#include <QStandardPaths>
#include <QSettings>
#include <QTemporaryDir>
#include <QAction>
#include <QPushButton>
#include <QSoundEffect>
#include <QLabel>
#include <QPlainTextEdit>
#include <QLineEdit>
#include <QClipboard>
#include <QScrollBar>
#include "window.h"
#include "autostart.h"
#include <QFile>
class WindowTests : public QObject {
 Q_OBJECT
 QTemporaryDir directory;
private slots:
 void initTestCase(){ QVERIFY(directory.isValid()); QCoreApplication::setOrganizationName("AeroClockTests"); QCoreApplication::setApplicationName("isolated"); QSettings::setDefaultFormat(QSettings::IniFormat); QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,directory.path()); QSettings::setPath(QSettings::IniFormat,QSettings::SystemScope,directory.path()); QStandardPaths::setTestModeEnabled(true); }
 void init(){QSettings s;s.clear();s.sync();}
 void scalingMatrix(){Window w; w.show(); const QStringList themes={"win7","vista","xp","classic","crt","frutiger"}; const QList<QSize> sizes={{480,220},{760,300},{1280,720}}; for(const auto &theme:themes)for(const auto &size:sizes)for(int mode=0;mode<5;mode++)for(int flags=0;flags<4;flags++){w.themeName=theme;w.theme();w.mode=static_cast<clockcore::Mode>(mode);w.seconds=flags&1;w.showDate=flags&2;w.resize(size);w.refresh();QApplication::processEvents();const auto *label=w.display;QFontMetrics metrics(label->font());QVERIFY2(metrics.horizontalAdvance(label->text())<=label->contentsRect().width()-10,qPrintable(theme));QVERIFY(metrics.height()<=label->contentsRect().height());} }
 void focusAndLongBcd(){Window w;w.show();w.resize(480,220);w.mode=clockcore::Mode::Bcd;w.seconds=true;w.showDate=true;w.color="#ff00aa";w.theme();w.refresh();w.setFocusMode(true);QApplication::processEvents();QVERIFY(w.focusMode);QVERIFY(!w.header->isVisible());QCOMPARE(w.display->text().size(),26);QFontMetrics fm(w.display->font());QVERIFY(fm.horizontalAdvance(w.display->text())<=w.display->contentsRect().width()-10);w.setFocusMode(false);QVERIFY(!w.focusMode);}
 void themeDuringMeasurement(){Window w; qint64 tick=10;w.elapsedNow=[&]{return tick;};w.stopwatch.start(tick);w.selectView(1);tick+=1234;for(const auto &theme:QStringList{"win7","vista","xp","classic","crt","frutiger"}){w.themeName=theme;w.theme();w.refresh();QCOMPARE(w.stopwatch.elapsed(tick),1234);}}
 void autostartIsolated(){QTemporaryDir d;QVERIFY(d.isValid());QString path=d.path()+"/autostart/aeroclock.desktop";QVERIFY(writeAutostartFile(path,"/tmp/Aero Clock/bin/aeroclock",true));QFile f(path);QVERIFY(f.open(QIODevice::ReadOnly));QVERIFY(f.readAll().contains("Exec=\"/tmp/Aero Clock/bin/aeroclock\""));f.close();QVERIFY(writeAutostartFile(path,"",false));QVERIFY(!QFile::exists(path));}
 void trayDisappears(){Window w;w.show();QApplication::processEvents();w.hide();w.hiddenForTray=true;w.trayAvailable=[] {return false;};w.checkTray();QVERIFY(w.isVisible());QVERIFY(!w.hiddenForTray);}
 void desktopTopmostSetting(){Window w;QAction *a=nullptr;for(auto *item:w.findChildren<QAction*>())if(item->text()=="Zawsze na wierzchu")a=item;QVERIFY(a);QVERIFY(a->isEnabled());a->setChecked(true);QSettings settings;QVERIFY(settings.value("desktop/topmost").toBool());a->setChecked(false);QVERIFY(!settings.value("desktop/topmost").toBool());}
 void desktopWithoutTray(){Window w;QVERIFY(!w.tray);QAction *action=nullptr;for(auto *a:w.findChildren<QAction*>())if(a->text()=="Minimalizuj do zasobnika")action=a;QVERIFY(action);QVERIFY(!action->isEnabled());}
 void desktopGeometry(){ {Window w;w.resize(810,340);w.close();} QSettings s;QCOMPARE(s.value("desktop/size").toSize(),QSize(810,340));{Window w;QCOMPARE(w.size(),QSize(810,340));} }
 void settingsRoundTrip(){ { Window w; w.mode=clockcore::Mode::Hexadecimal;w.seconds=false;w.showDate=true;w.zone="UTC";w.themeName="crt";w.color="#123456";w.save(); } {Window w;QCOMPARE(w.mode,clockcore::Mode::Hexadecimal);QVERIFY(!w.seconds);QVERIFY(w.showDate);QCOMPARE(w.zone,"UTC");QCOMPARE(w.themeName,"crt");QCOMPARE(w.color,"#123456");} }
 void missingSettings(){Window w;QCOMPARE(w.mode,clockcore::Mode::Binary);QVERIFY(w.seconds);QVERIFY(!w.showDate);QCOMPARE(w.zone,"Europe/Warsaw");QCOMPARE(w.themeName,"win7");QVERIFY(w.color.isEmpty());}
 void multipleLaps(){Window w; w.selectView(1); w.stopwatch.start(w.monotonic.elapsed()-90000000); QPushButton *lap=nullptr; for(auto *b:w.findChildren<QPushButton*>())if(b->text()=="Okrążenie")lap=b; QVERIFY(lap); lap->click();lap->click();lap->click(); QCOMPARE(w.lapTimes.size(),3); QVERIFY(w.lapTimes[0]>=w.lapTimes[1]); QVERIFY(w.lapTimes[2]>=90000000); QVERIFY(w.laps->text().contains("#3")); }
 void invalidSettings(){QSettings s;s.setValue("mode","nonsense");s.setValue("seconds","not-a-bool");s.setValue("date","not-a-bool");s.setValue("zone","bad/zone");s.setValue("theme","unknown");s.setValue("color","invalid");s.sync();Window w;QCOMPARE(w.mode,clockcore::Mode::Binary);QVERIFY(w.seconds);QVERIFY(!w.showDate);QCOMPARE(w.zone,"Europe/Warsaw");QCOMPARE(w.themeName,"win7");QVERIFY(w.color.isEmpty());}
 void resetSettings(){Window w;w.mode=clockcore::Mode::Bcd;w.seconds=false;w.showDate=true;w.zone="UTC";w.themeName="crt";w.color="#123456";w.save();auto actions=w.findChildren<QAction*>();QAction *reset=nullptr;for(auto *a:actions)if(a->text()=="Przywróć ustawienia")reset=a;QVERIFY(reset);reset->trigger();Window again;QCOMPARE(again.mode,clockcore::Mode::Binary);QVERIFY(again.seconds);QVERIFY(!again.showDate);QCOMPARE(again.zone,"Europe/Warsaw");QCOMPARE(again.themeName,"win7");QVERIFY(again.color.isEmpty());}
 void wallClockAndAlarm(){Window w; qint64 tick=1000; QDateTime wall(QDate(2024,1,1),QTime(12,0),QTimeZone::UTC); int plays=0,stops=0; w.elapsedNow=[&]{return tick;};w.wallNow=[&]{return wall;};w.playAlarm=[&]{++plays;};w.stopAlarm=[&]{++stops;};w.stopwatch.start(tick);w.countdown.reset(1000);w.countdown.start(tick);w.selectView(3);wall=wall.addDays(-1000);tick+=999;w.refresh();QCOMPARE(w.stopwatch.elapsed(tick),999);QCOMPARE(w.countdown.remaining(tick),1);QCOMPARE(plays,0);wall=wall.addDays(2000);++tick;w.refresh();w.refresh();w.selectView(1);QCOMPARE(plays,1);QCOMPARE(w.stopwatch.elapsed(tick),1000);QPushButton *stop=nullptr;for(auto *b:w.findChildren<QPushButton*>())if(b->text()=="Zatrzymaj alarm")stop=b;QVERIFY(stop);stop->click();QCOMPARE(stops,1);w.refresh();QCOMPARE(plays,1);}
 void converterInteraction(){Window w;w.show();w.resize(480,220);w.selectView(3);QApplication::processEvents();auto *out=w.findChild<QPlainTextEdit*>("converterResults");QVERIFY(out);QVERIFY(out->isVisible());QVERIFY(out->isEnabled());QVERIFY(out->isReadOnly());out->selectAll();out->copy();QCOMPARE(QApplication::clipboard()->text(),out->toPlainText());out->setFocus();QVERIFY(out->hasFocus());QVERIFY(out->width()>0);QVERIFY(out->height()>0);QVERIFY(w.rect().contains(out->mapTo(&w,QPoint(0,0))));if(qEnvironmentVariableIsSet("AEROCLOCK_TEST_CAPTURE")){w.resize(760,300);QApplication::processEvents();QVERIFY(w.grab().save(qEnvironmentVariable("AEROCLOCK_TEST_CAPTURE")));}}
 void converterLongOutput(){Window w;w.show();w.resize(480,220);w.selectView(3);w.input->setText(QString(256,'9'));QApplication::processEvents();auto *out=w.findChild<QPlainTextEdit*>("converterResults");QVERIFY(out);QVERIFY(out->isReadOnly());QVERIFY(out->toPlainText().contains(QString(256,'9')));QVERIFY(out->horizontalScrollBar()->maximum()>0);}
 void viewsAndAlarm(){Window w;auto now=w.monotonic.elapsed();w.stopwatch.start(now-90000000);w.countdown.reset(1000);w.countdown.start(now-1000);w.selectView(3);QVERIFY(w.stopwatch.elapsed(w.monotonic.elapsed())>=90000000);QVERIFY(w.countdown.finished(w.monotonic.elapsed()));QVERIFY(w.alarmed);w.stopAlarm();for(int i=0;i<5;i++)w.refresh();QVERIFY(w.alarmed);w.selectView(1);QCOMPARE(w.lapTimes.size(),0);}
};
QTEST_MAIN(WindowTests)
#include "window_tests.moc"
