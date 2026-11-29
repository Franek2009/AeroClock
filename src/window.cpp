#include "window.h"
#include "themes.h"
#include "autostart.h"
#include "clockdisplay.h"
#include <QApplication>
#include <QSystemTrayIcon>
#include <QStyle>
#include <QScreen>
#include <QScrollArea>
#include <QSaveFile>
#include <QMessageBox>
#include <QCloseEvent>
#include <QGuiApplication>
#include <QSoundEffect>
#include <QFile>
#include <QDir>
#include <QtEndian>
#include <cmath>
#include <QStandardPaths>
#include <QColorDialog>
#include <QComboBox>
#include <QDateTime>
#include <QFormLayout>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTextEdit>
#include <QMenu>
#include <QMenuBar>
#include <QActionGroup>
#include <QWidgetAction>
#include <QPushButton>
#include <QSettings>
#include <QShortcut>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QResizeEvent>
#include <algorithm>
using namespace clockcore;
static bool editingText(){auto *w=QApplication::focusWidget();return qobject_cast<QLineEdit*>(w)||qobject_cast<QPlainTextEdit*>(w)||qobject_cast<QTextEdit*>(w);}
Window::Window() {
 QSettings s; bool modeOk=false; int m=s.value("mode",0).toInt(&modeOk); if(modeOk&&m>=0&&m<=4) mode=static_cast<Mode>(m); auto readBool=[&s](const char *key,bool fallback){const auto v=s.value(key); if(!v.isValid()) return fallback; const auto text=v.toString().toLower(); if(text=="true"||text=="1") return true; if(text=="false"||text=="0") return false; return fallback;}; seconds=readBool("seconds",true); showDate=readBool("date",false); zone="local"; QString z=s.value("zone",zone).toString(); if(z=="local"||QTimeZone(z.toUtf8()).isValid()) zone=z; QString t=s.value("theme","win7").toString(); if(QStringList{"win7","vista","xp","classic","crt","frutiger"}.contains(t)) themeName=t; QString c=s.value("color").toString(); if(QColor(c).isValid()) color=c;
 setWindowTitle("AeroClock"); setObjectName("root"); resize(760,300); setMinimumSize(480,220); monotonic.start(); elapsedNow=[this]{return monotonic.elapsed();}; wallNow=[]{return QDateTime::currentDateTimeUtc();};localZone=[]{return QTimeZone::systemTimeZone();}; if(QCoreApplication::arguments().contains("--capture")) wallNow=[]{return QDateTime(QDate(2024,1,1),QTime(11,34,56),QTimeZone::UTC);};
 auto *layout=new QVBoxLayout(this); header=new QWidget; header->setObjectName("header"); auto *top=new QHBoxLayout(header); top->setContentsMargins(0,0,0,0); menuBar=new QMenuBar(header);menuBar->setNativeMenuBar(false);top->addWidget(menuBar);layout->addWidget(header);
 auto *content=new QWidget; content->setObjectName("content"); auto *body=new QVBoxLayout(content); body->setContentsMargins(20,20,20,20); body->setSpacing(8); layout->addWidget(content,1); display=new ClockDisplay; display->setObjectName("screen"); body->addWidget(display,1); date=new QLabel; date->setAlignment(Qt::AlignCenter); body->addWidget(date);
 views=new QStackedWidget; body->addWidget(views); views->addWidget(new QWidget); views->setVisible(false);
 auto makeButton=[](const QString &text,QHBoxLayout *row){auto *b=new QPushButton(text);row->addWidget(b);return b;};
 auto *sw=new QWidget; auto *swl=new QVBoxLayout(sw); auto *swr=new QHBoxLayout; auto *start=makeButton("Start / pauza",swr); auto *lapButton=makeButton("Okrążenie",swr); auto *reset=makeButton("Reset",swr); swl->addLayout(swr); laps=new QLabel; laps->setAlignment(Qt::AlignTop); auto *lapScroll=new QScrollArea;lapScroll->setWidgetResizable(true);lapScroll->setWidget(laps);lapScroll->setMinimumHeight(0);lapScroll->setMaximumHeight(150);swl->addWidget(lapScroll); views->addWidget(sw);
 connect(start,&QPushButton::clicked,this,[this]{auto now=elapsedNow(); if(stopwatch.running()) stopwatch.pause(now);else stopwatch.start(now);refresh();}); connect(reset,&QPushButton::clicked,this,[this]{stopwatch.reset();lap=0;lapTimes.clear();laps->clear();refresh();}); connect(lapButton,&QPushButton::clicked,this,[this]{if(stopwatch.running()){ lapTimes.prepend(stopwatch.elapsed(elapsedNow())); ++lap; refresh(); }});
 auto *tm=new QWidget; auto *tml=new QVBoxLayout(tm); auto *tr=new QHBoxLayout; hours=new QSpinBox;minutes=new QSpinBox;secs=new QSpinBox; hours->setRange(0,99);minutes->setRange(0,59);secs->setRange(0,59); minutes->setValue(5); tr->addWidget(hours);tr->addWidget(minutes);tr->addWidget(secs); auto *ts=makeButton("Start / pauza",tr);auto *resetTimer=makeButton("Reset",tr);tml->addLayout(tr);message=new QLabel;tml->addWidget(message);auto *stopAlarmButton=new QPushButton("Zatrzymaj alarm"); tml->addWidget(stopAlarmButton); connect(stopAlarmButton,&QPushButton::clicked,this,[this]{stopAlarm();}); views->addWidget(tm);
 connect(ts,&QPushButton::clicked,this,[this]{auto n=elapsedNow(); if(countdown.running(n)) countdown.pause(n); else {if(countdown.remaining(n)==0){qint64 duration=(hours->value()*3600+minutes->value()*60+secs->value())*1000LL;if(!duration){message->setText("Podaj czas większy od zera.");return;}countdown.reset(duration);if(alarmed)stopAlarm();alarmed=false;message->clear();}countdown.start(n);}refresh();}); connect(resetTimer,&QPushButton::clicked,this,[this]{countdown.reset(0);alarmed=false;stopAlarm();message->clear();refresh();});
 auto *conv=new QWidget;auto *cl=new QFormLayout(conv);base=new QComboBox;base->addItems({"BIN","DEC","HEX","OCT","BCD"});base->setCurrentIndex(1);input=new QLineEdit("42");auto *out=new QPlainTextEdit;out->setObjectName("converterResults");out->setReadOnly(true);out->setLineWrapMode(QPlainTextEdit::NoWrap);out->setMinimumHeight(110);cl->addRow("System",base);cl->addRow("Liczba",input);cl->addRow(out); views->addWidget(conv);
 auto updateConv=[this,out]{auto c=convert(input->text(),base->currentIndex());if(!c.error.isEmpty()){out->setPlainText(c.error);return;}QStringList lines;QStringList names={"BIN","DEC","HEX","OCT","BCD"};for(int i=0;i<5;i++) lines<<names[i]+": "+c.values[i];out->setPlainText(lines.join('\n')); }; connect(input,&QLineEdit::textChanged,this,updateConv);connect(base,&QComboBox::currentIndexChanged,this,updateConv);updateConv();
 auto *menu=new QMenu(this); auto *fileMenu=menuBar->addMenu("&Plik"); auto *viewMenu=menuBar->addMenu("&Widok"); auto *clockMenu=menuBar->addMenu("&Zegar"); auto *tools=menuBar->addMenu("&Narzędzia"); auto *themes=menuBar->addMenu("&Motyw"); auto *options=menuBar->addMenu("&Ustawienia"); auto *help=menuBar->addMenu("&Pomoc"); for(auto *m:{fileMenu,viewMenu,clockMenu,tools,themes,options,help})menu->addMenu(m);auto *exitAction=fileMenu->addAction("Zakończ");connect(exitAction,&QAction::triggered,this,&QWidget::close);auto *about=help->addAction("O AeroClock");connect(about,&QAction::triggered,this,[this]{QMessageBox::about(this,"AeroClock","AeroClock — zegar i narzędzia czasu");});QStringList names={"Zegar","Stoper","Minutnik","Konwerter"}; for(int i=0;i<4;i++){auto *a=tools->addAction(names[i]);connect(a,&QAction::triggered,this,[this,i]{selectView(i);});auto *key=new QShortcut(QKeySequence(QString::number(i+1)),this);textSensitiveShortcuts.append(key); connect(key,&QShortcut::activated,this,[this,i]{if(!editingText())selectView(i);});}
 auto *systems=clockMenu->addMenu("System liczbowy"); modeGroup=new QActionGroup(this); modeGroup->setExclusive(true);QStringList systemsNames={"BIN","DEC","HEX","OCT","BCD"};for(int i=0;i<5;i++){auto *a=systems->addAction(systemsNames[i]);a->setCheckable(true);a->setData(i);modeGroup->addAction(a);connect(a,&QAction::triggered,this,[this,i]{mode=static_cast<Mode>(i);save();refresh();});}
 auto *sec=clockMenu->addAction("Sekundy");sec->setCheckable(true);sec->setChecked(seconds);connect(sec,&QAction::toggled,this,[this](bool b){seconds=b;save();refresh();});auto *dt=clockMenu->addAction("Data");dt->setCheckable(true);dt->setChecked(showDate);connect(dt,&QAction::toggled,this,[this](bool b){showDate=b;save();refresh();});
 auto *zones=clockMenu->addMenu("Strefa czasowa");zoneGroup=new QActionGroup(this);zoneGroup->setExclusive(true);auto *searchAction=new QWidgetAction(zones);auto *zoneSearch=new QLineEdit;zoneSearch->setPlaceholderText("Szukaj strefy…");searchAction->setDefaultWidget(zoneSearch);zones->addAction(searchAction);auto addZone=[this,zones](const QString &id,const QString &label){auto *a=zones->addAction(label);a->setCheckable(true);a->setData(id);zoneGroup->addAction(a);connect(a,&QAction::triggered,this,[this,id]{zone=id;save();refresh();});};addZone("local","Lokalna (systemowa)");for(const auto &id:QTimeZone::availableTimeZoneIds())addZone(QString::fromUtf8(id),QString::fromUtf8(id));connect(zoneSearch,&QLineEdit::textChanged,zones,[this](const QString &q){for(auto *a:zoneGroup->actions())a->setVisible(a->text().contains(q,Qt::CaseInsensitive));});
 themeGroup=new QActionGroup(this);themeGroup->setExclusive(true);QStringList ids={"win7","vista","xp","classic","crt","frutiger"};QStringList labels={"Windows 7 Aero","Windows Vista","Windows XP Luna","Windows 98","CRT Terminal","Frutiger Aero"};for(int i=0;i<ids.size();i++){auto *a=themes->addAction(labels[i]);a->setCheckable(true);a->setData(ids[i]);themeGroup->addAction(a);connect(a,&QAction::triggered,this,[this,ids,i]{themeName=ids[i];color.clear();theme();save();refresh();});} auto *custom=themes->addAction("Kolor cyfr…");connect(custom,&QAction::triggered,this,[this]{QColor c=QColorDialog::getColor(Qt::white,this);if(c.isValid()){color=c.name();theme();save();}});auto *def=themes->addAction("Kolor domyślny");connect(def,&QAction::triggered,this,[this]{color.clear();theme();save();});
 auto *resetSettings=options->addAction("Przywróć ustawienia zegara"); connect(resetSettings,&QAction::triggered,this,[this,sec,dt]{ mode=Mode::Binary; zone="local"; themeName="win7"; color.clear(); seconds=true; showDate=false; sec->setChecked(true); dt->setChecked(false); setFocusMode(false); theme(); save(); refresh(); });
 trayAvailable=[] {return QSystemTrayIcon::isSystemTrayAvailable();}; minimizeToTray=s.value("desktop/minimizeToTray",false).toBool();
 if(QSystemTrayIcon::isSystemTrayAvailable()) {tray=new QSystemTrayIcon(style()->standardIcon(QStyle::SP_ComputerIcon),this);auto *trayMenu=new QMenu(this);auto *restore=trayMenu->addAction("Otwórz AeroClock");connect(restore,&QAction::triggered,this,[this]{hiddenForTray=false;showNormal();raise();activateWindow();});auto *quit=trayMenu->addAction("Zakończ");connect(quit,&QAction::triggered,qApp,&QApplication::quit);tray->setContextMenu(trayMenu);tray->setToolTip("AeroClock");connect(tray,&QSystemTrayIcon::activated,this,[this](QSystemTrayIcon::ActivationReason r){if(r==QSystemTrayIcon::Trigger){hiddenForTray=false;showNormal();raise();activateWindow();}});tray->show();}
 auto *autostart=options->addAction("Uruchamiaj po zalogowaniu");autostart->setCheckable(true);
#ifdef Q_OS_WIN
 const QString runKey="HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run"; QSettings runSettings(runKey,QSettings::NativeFormat); autostart->setChecked(runSettings.contains("AeroClock"));
 connect(autostart,&QAction::toggled,this,[this,autostart,runKey](bool on){QSettings run(runKey,QSettings::NativeFormat);if(on)run.setValue("AeroClock",QString("\"%1\"").arg(QDir::toNativeSeparators(QCoreApplication::applicationFilePath())));else run.remove("AeroClock");run.sync();if(run.status()!=QSettings::NoError){autostart->blockSignals(true);autostart->setChecked(!on);autostart->blockSignals(false);QMessageBox::warning(this,"AeroClock","Nie udało się zmienić autostartu.");}});
#elif defined(Q_OS_LINUX)
 const QString autoDir=QStandardPaths::writableLocation(QStandardPaths::ConfigLocation)+"/autostart";const QString autoPath=autoDir+"/aeroclock.desktop";autostart->setChecked(QFile::exists(autoPath));
 connect(autostart,&QAction::toggled,this,[this,autostart,autoPath](bool on){const bool ok=writeAutostartFile(autoPath,QCoreApplication::applicationFilePath(),on);if(!ok){autostart->blockSignals(true);autostart->setChecked(!on);autostart->blockSignals(false);QMessageBox::warning(this,"AeroClock","Nie udało się zmienić autostartu.");}});
#else
 autostart->setEnabled(false);
#endif
 auto *trayOption=options->addAction("Minimalizuj do zasobnika");trayOption->setCheckable(true);trayOption->setChecked(minimizeToTray && tray);trayOption->setEnabled(tray);connect(trayOption,&QAction::toggled,this,[this](bool b){minimizeToTray=b;QSettings().setValue("desktop/minimizeToTray",b);});
 auto *topmost=options->addAction("Zawsze na wierzchu");topmost->setCheckable(true);topmost->setEnabled(!QGuiApplication::platformName().startsWith("wayland"));topmost->setChecked(topmost->isEnabled()&&s.value("desktop/topmost",false).toBool());if(topmost->isChecked())setWindowFlag(Qt::WindowStaysOnTopHint,true);connect(topmost,&QAction::toggled,this,[this](bool b){QSettings().setValue("desktop/topmost",b);setWindowFlag(Qt::WindowStaysOnTopHint,b);show();});
 const QSize savedSize=s.value("desktop/size").toSize();if(savedSize.isValid())resize(savedSize.expandedTo(minimumSize()).boundedTo(QSize(7680,4320)));if(!QGuiApplication::platformName().startsWith("wayland")&&s.contains("desktop/position")){QPoint saved=s.value("desktop/position").toPoint();QRect titleArea(saved,QSize(size().width(),40));bool visible=false;for(auto *screen:QGuiApplication::screens()){const QRect area=screen->availableGeometry();const QRect intersection=area.intersected(titleArea);if(saved.y()>=area.top()&&intersection.width()>=80&&intersection.height()>=40){visible=true;break;}}if(visible)move(saved);else if(auto *screen=QGuiApplication::primaryScreen())move(screen->availableGeometry().topLeft()+QPoint(24,24));}
 auto *screensaver=viewMenu->addAction("Pełnoekranowy zegar");connect(screensaver,&QAction::triggered,this,[this]{selectView(0);showFullScreen();});
 auto *full=viewMenu->addAction("Pełny ekran");connect(full,&QAction::triggered,this,[this]{isFullScreen()?showNormal():showFullScreen();});auto *frameless=viewMenu->addAction("Bez ramek");frameless->setCheckable(true);connect(frameless,&QAction::toggled,this,[this](bool b){setWindowFlag(Qt::FramelessWindowHint,b);show();});setContextMenuPolicy(Qt::CustomContextMenu);connect(this,&QWidget::customContextMenuRequested,this,[this,menu](const QPoint&p){menu->exec(mapToGlobal(p));});
 auto *f=new QShortcut(QKeySequence("F"),this);textSensitiveShortcuts.append(f);connect(f,&QShortcut::activated,this,[this]{if(!editingText()){selectView(0);setFocusMode(!focusMode);}});auto *esc=new QShortcut(QKeySequence(Qt::Key_Escape),this);connect(esc,&QShortcut::activated,this,[this]{if(focusMode)setFocusMode(false);else if(isFullScreen())showNormal();});
 connect(qApp,&QApplication::focusChanged,this,[this](QWidget*,QWidget *now){const bool edit=qobject_cast<QLineEdit*>(now)||qobject_cast<QPlainTextEdit*>(now)||qobject_cast<QTextEdit*>(now);for(auto *shortcut:textSensitiveShortcuts)shortcut->setEnabled(!edit);});
 // Generate a license-free 880 Hz PCM tone in the per-user cache.
 const QString dir=QStandardPaths::writableLocation(QStandardPaths::CacheLocation); QDir().mkpath(dir); const QString path=dir+"/alarm.wav";
 QFile file(path); if(file.open(QIODevice::WriteOnly)){ QByteArray pcm; const int rate=22050, samples=rate/4; pcm.reserve(samples*2); for(int i=0;i<samples;i++){qint16 v=qint16(9000.0 * std::sin(2.0*3.141592653589793*880*i/rate) * (1.0-double(i)/samples)); char b[2]; qToLittleEndian<qint16>(v,b); pcm.append(b,2);} QByteArray wav; auto u16=[&](quint16 n){char b[2];qToLittleEndian(n,b);wav.append(b,2);};auto u32=[&](quint32 n){char b[4];qToLittleEndian(n,b);wav.append(b,4);};wav.append("RIFF",4);u32(36+pcm.size());wav.append("WAVEfmt ",8);u32(16);u16(1);u16(1);u32(rate);u32(rate*2);u16(2);u16(16);wav.append("data",4);u32(pcm.size());wav+=pcm;file.write(wav);file.close();}
 #ifdef AEROCLOCK_TEST_AUDIO
 playAlarm=[]{}; stopAlarm=[]{};
#else
 alarm=new QSoundEffect(this); alarm->setSource(QUrl::fromLocalFile(path)); alarm->setLoopCount(QSoundEffect::Infinite); alarm->setVolume(0.5f); playAlarm=[this]{alarm->play();}; stopAlarm=[this]{alarm->stop();};
#endif
 auto *trayWatch=new QTimer(this); connect(trayWatch,&QTimer::timeout,this,[this]{checkTray();});trayWatch->start(1000);
 auto *timer=new QTimer(this);connect(timer,&QTimer::timeout,this,[this]{refresh();});timer->start(100);theme();refresh();
}
Window::~Window(){disconnect(qApp,nullptr,this,nullptr);}
void Window::selectView(int i){if(i!=0 && focusMode)setFocusMode(false);views->setCurrentIndex(i);views->setVisible(i!=0);refresh();}
void Window::setFocusMode(bool on){focusMode=on;header->setVisible(!on);setWindowFlag(Qt::FramelessWindowHint,on);show();}
void Window::save(){QSettings s;s.setValue("mode",int(mode));s.setValue("seconds",seconds);s.setValue("date",showDate);s.setValue("zone",zone);s.setValue("theme",themeName);s.setValue("color",color);}
void Window::theme(){setStyleSheet(themeStyle(themeName,color));setMinimumWidth(qMax(480,menuBar->sizeHint().width()+40));}
void Window::syncMenu(){if(!modeGroup)return;if(syncedMode!=int(mode)){syncedMode=int(mode);for(auto *a:modeGroup->actions())a->setChecked(a->data().toInt()==syncedMode);}if(syncedTheme!=themeName){syncedTheme=themeName;for(auto *a:themeGroup->actions())a->setChecked(a->data().toString()==syncedTheme);}if(syncedZone!=zone){syncedZone=zone;for(auto *a:zoneGroup->actions())a->setChecked(a->data().toString()==syncedZone);}}
void Window::refresh(){syncMenu();auto now=elapsedNow();if(countdown.finished(now)&&!alarmed){alarmed=true;message->setText("Czas minął!");playAlarm();}QDateTime current=wallNow();if(zone=="local"){const auto z=localZone();current=z.isValid()?current.toTimeZone(z):current.toLocalTime();}else current=current.toTimeZone(QTimeZone(zone.toUtf8()));int view=views->currentIndex();QString text;if(view==0)text=format(current.time(),mode,seconds);else if(view==1||view==2){qint64 ms=view==1?stopwatch.elapsed(now):countdown.remaining(now);text=formatDuration(ms,mode,view==2);}QStringList lapLines; for(int i=0;i<lapTimes.size();++i) lapLines << QString("#%1  %2").arg(lapTimes.size()-i).arg(formatDuration(lapTimes[i],mode)); laps->setText(lapLines.join('\n')); display->setVisible(view!=3);static_cast<ClockDisplay*>(display)->setClockText(text);date->setVisible(view==0&&showDate);date->setText(current.date().toString("dd.MM.yyyy"));}

void Window::applyOptions(const QString &m,const QString &t,const QString &z,const QString &v){if(!m.isEmpty()){int i=QStringList{"BIN","DEC","HEX","OCT","BCD"}.indexOf(m);if(i>=0)mode=static_cast<Mode>(i);}if(!t.isEmpty())themeName=t;if(!z.isEmpty())zone=z;theme();if(!v.isEmpty()){int i=QStringList{"clock","stopwatch","timer","converter"}.indexOf(v);if(i>=0)selectView(i);}refresh();}

void Window::closeEvent(QCloseEvent *event){QSettings s;if(!isFullScreen()&&!isMaximized()){s.setValue("desktop/size",size());if(!QGuiApplication::platformName().startsWith("wayland"))s.setValue("desktop/position",pos());}QWidget::closeEvent(event);}
void Window::changeEvent(QEvent *event){QWidget::changeEvent(event);if(event->type()==QEvent::WindowStateChange&&isMinimized()&&minimizeToTray&&tray)QTimer::singleShot(0,this,[this]{if(trayAvailable()){hiddenForTray=true;hide();}else showNormal();});}

void Window::checkTray(){if(hiddenForTray&&!trayAvailable()){hiddenForTray=false;showNormal();raise();activateWindow();}}
