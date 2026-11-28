#include "window.h"
#include "cli.h"
#include <QCoreApplication>
#include <QTextStream>
#include <QApplication>
#include <QTimer>
#include <QSettings>
#include <QTemporaryDir>
#include <QKeyEvent>
int main(int argc, char **argv) {
    QStringList raw; for(int i=0;i<argc;++i)raw << QString::fromLocal8Bit(argv[i]);
    const bool capture=raw.contains("--capture")||raw.contains("--screenshot");
    auto options=capture?CliOptions{}:parseCli(raw);
    if(!options.error.isEmpty()){QTextStream(stderr)<<options.error<<Qt::endl;return 2;}
    if(options.help){QTextStream(stdout)<<"AeroClock: --print | --json [--mode BIN|DEC|HEX|OCT|BCD] [--zone ID] [--theme ID] [--view clock|stopwatch|timer|converter]\n";return 0;}
    if(options.print){QCoreApplication app(argc,argv);QTextStream(stdout)<<renderCli(options)<<Qt::endl;return 0;}
    QApplication app(argc, argv);
    const auto args=app.arguments();
    QTemporaryDir captureSettings;
    if (args.contains("--capture")) { QSettings::setDefaultFormat(QSettings::IniFormat); QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,captureSettings.path()); QSettings s; s.setValue("theme",qEnvironmentVariable("AEROCLOCK_CAPTURE_THEME","win7")); s.setValue("mode",0); s.setValue("date",false); s.setValue("seconds",true); s.setValue("color",""); }
    Window window; window.applyOptions(options.mode,options.theme,options.zone,options.view); if(qEnvironmentVariableIsSet("AEROCLOCK_CAPTURE_MIN")) window.resize(480,220); window.show();
    if (args.contains("--capture")) {
        QTimer::singleShot(200, &window, [&]{ if(qEnvironmentVariableIsSet("AEROCLOCK_CAPTURE_FOCUS")){ QKeyEvent focus(QEvent::KeyPress,Qt::Key_F,Qt::NoModifier); QApplication::sendEvent(&window,&focus); } int view=qEnvironmentVariableIntValue("AEROCLOCK_CAPTURE_VIEW"); if(view>0 && view<4){ QKeyEvent press(QEvent::KeyPress, Qt::Key_1+view, Qt::NoModifier); QApplication::sendEvent(&window,&press); QKeyEvent release(QEvent::KeyRelease, Qt::Key_1+view, Qt::NoModifier); QApplication::sendEvent(&window,&release); } });
        QTimer::singleShot(600, &window, [&]{ window.grab().save(qEnvironmentVariable("AEROCLOCK_CAPTURE_FILE","screenshot.png")); app.quit(); });
    }
    if (app.arguments().contains("--screenshot")) QTimer::singleShot(500, &window, [&]{ window.grab().save("screenshot.png"); app.quit(); });
    return app.exec();
}
