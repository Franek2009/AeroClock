#include "autostart.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QRegularExpression>
bool writeAutostartFile(const QString &path,const QString &executable,bool enabled){
 if(!enabled)return !QFile::exists(path)||QFile::remove(path);
 if(executable.isEmpty()||executable.contains('=')||executable.contains(QRegularExpression("[\\x00-\\x1f\\x7f]")))return false;
 QString exe=executable;exe.replace("%","%%").replace("\\","\\\\").replace("\"","\\\"").replace("$","\\$").replace("`","\\`");
 exe.replace("\\","\\\\");

 if(!QDir().mkpath(QFileInfo(path).absolutePath()))return false;
 QSaveFile f(path);if(!f.open(QIODevice::WriteOnly))return false;
 const auto data=QString("[Desktop Entry]\nType=Application\nName=AeroClock\nExec=\"%1\"\nTerminal=false\n").arg(exe).toUtf8();return f.write(data)==data.size()&&f.commit();
}
