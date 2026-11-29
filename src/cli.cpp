#include "cli.h"
#include "clock.h"
#include <QDateTime>
#include <QTimeZone>
#include <QJsonDocument>
#include <QJsonObject>
CliOptions parseCli(const QStringList &args){
 CliOptions o; for(int i=1;i<args.size();++i){const auto a=args[i]; if(a=="--print")o.print=true;else if(a=="--json"){o.json=true;o.print=true;}else if(a=="--help"||a=="-h")o.help=true;else if(a=="--mode"||a=="--theme"||a=="--zone"||a=="--view"){if(++i>=args.size()){o.error="Brak wartości dla "+a;break;} if(a=="--mode")o.mode=args[i].toUpper();else if(a=="--theme")o.theme=args[i].toLower();else if(a=="--zone")o.zone=args[i];else o.view=args[i].toLower();}else{o.error="Nieznany argument: "+a;break;}}
 if(o.error.isEmpty()&&!o.mode.isEmpty()&&!QStringList{"BIN","DEC","HEX","OCT","BCD"}.contains(o.mode))o.error="Nieznany system liczbowy";
 if(o.error.isEmpty()&&!o.theme.isEmpty()&&!QStringList{"win7","vista","xp","classic","crt","frutiger"}.contains(o.theme))o.error="Nieznany motyw";
 if(o.error.isEmpty()&&!o.view.isEmpty()&&!QStringList{"clock","stopwatch","timer","converter"}.contains(o.view))o.error="Nieznany widok";
 if(o.error.isEmpty()&&!o.zone.isEmpty()&&o.zone!="local"&&!QTimeZone(o.zone.toUtf8()).isValid())o.error="Nieznana strefa czasowa";
 if(o.error.isEmpty()&&o.print&&!o.view.isEmpty()&&o.view!="clock")o.error="Tryb tekstowy obsługuje wyłącznie zegar";
 return o;
}
QString renderCli(const CliOptions &o){QStringList modes={"BIN","DEC","HEX","OCT","BCD"};int m=modes.indexOf(o.mode);if(m<0)m=0;auto now=QDateTime::currentDateTimeUtc();const auto z=(o.zone.isEmpty()||o.zone=="local")?QTimeZone::systemTimeZone():QTimeZone(o.zone.toUtf8());now=z.isValid()?now.toTimeZone(z):now.toLocalTime();auto result=clockcore::format(now.time(),static_cast<clockcore::Mode>(m));if(!o.json)return result;QJsonObject obj{{"text",result},{"tooltip",now.toString(Qt::ISODate)},{"class","aeroclock"}};return QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));}
