#pragma once
#include <QWidget>
#include <QElapsedTimer>
#include <functional>
#include "clock.h"
#include "tools.h"
class QShortcut; class QMenuBar; class QActionGroup; class QSystemTrayIcon; class QCloseEvent; class QEvent; class QSoundEffect; class QLabel; class QStackedWidget; class QLineEdit; class QComboBox; class QSpinBox;
class Window : public QWidget {
public: Window(); ~Window() override; void applyOptions(const QString &mode, const QString &theme, const QString &zone, const QString &view);
 friend class WindowTests;
protected: void closeEvent(QCloseEvent *event) override; void changeEvent(QEvent *event) override;
private:
 void syncMenu(); void checkTray(); void refresh(); void setFocusMode(bool on); void theme(); void save(); void selectView(int index);
 QLabel *display,*date,*laps,*message; QStackedWidget *views; QLineEdit *input; QComboBox *base; QSpinBox *hours,*minutes,*secs;
 clockcore::Mode mode=clockcore::Mode::Binary; bool seconds=true,showDate=false,alarmed=false; QString zone="local",themeName="win7",color; QElapsedTimer monotonic; clockcore::Stopwatch stopwatch; clockcore::Countdown countdown; std::function<qint64()> elapsedNow; std::function<QDateTime()> wallNow; std::function<QTimeZone()> localZone; std::function<void()> playAlarm, stopAlarm; int lap=0; QList<qint64> lapTimes; bool focusMode=false; QWidget *header=nullptr; QSoundEffect *alarm=nullptr; QList<QShortcut*> textSensitiveShortcuts; int syncedMode=-1; QString syncedTheme, syncedZone; QMenuBar *menuBar=nullptr; QActionGroup *modeGroup=nullptr, *themeGroup=nullptr, *zoneGroup=nullptr; QSystemTrayIcon *tray=nullptr; bool minimizeToTray=false; bool hiddenForTray=false; std::function<bool()> trayAvailable;
};
