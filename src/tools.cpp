#include "tools.h"
#include <QRegularExpression>
#include <algorithm>
namespace clockcore {
void Stopwatch::start(qint64 now) { if (!active) { started=now; active=true; } }
void Stopwatch::pause(qint64 now) { if (active) { accumulated=elapsed(now); active=false; } }
void Stopwatch::reset() { accumulated=0; active=false; }
qint64 Stopwatch::elapsed(qint64 now) const { return accumulated+(active ? std::max<qint64>(0,now-started) : 0); }
void Countdown::start(qint64 now) { if (!active && left>0) { started=now; active=true; configured=true; } }
void Countdown::pause(qint64 now) { if(active) { left=remaining(now); active=false; } }
void Countdown::reset(qint64 duration) { left=std::max<qint64>(0,duration); active=false; configured=left>0; }
qint64 Countdown::remaining(qint64 now) const { return std::max<qint64>(0,left-(active ? std::max<qint64>(0,now-started) : 0)); }
bool Countdown::running(qint64 now) const { return active && remaining(now)>0; }
bool Countdown::finished(qint64 now) const { return configured && remaining(now)==0; }
static QString mulAdd(QString n,int base,int digit) { int carry=digit; for(int i=n.size()-1;i>=0;--i){ int x=(n[i].unicode()-'0')*base+carry; n[i]=QChar('0'+x%10); carry=x/10; } while(carry){n.prepend(QChar('0'+carry%10));carry/=10;} while(n.size()>1 && n[0]=='0') n.remove(0,1); return n; }
static QString output(QString n,int base) { if(n=="0") return n; QString out; while(n!="0"){int rem=0; QString q; for(auto c:n){int v=rem*10+c.unicode()-'0'; if(!q.isEmpty()||v/base) q+=QChar('0'+v/base); rem=v%base;} out.prepend(QChar("0123456789ABCDEF"[rem])); n=q.isEmpty()?"0":q;} return out; }
Conversion convert(const QString &input,int source) {
 if(source<0||source>4) return {{},"Nieznany system liczbowy."};
 QString s=input.trimmed().toUpper(); if(source==4) s.remove(QRegularExpression("\\s+"));
 if(s.isEmpty()||s.size()>256) return {{},"Podaj liczbę (maksymalnie 256 znaków)."};
 QString decimal="0";
 if(source==4){ if(s.size()%4) return {{},"BCD wymaga grup po 4 bity."}; for(int i=0;i<s.size();i+=4){int v=0; for(int j=0;j<4;j++){if(s[i+j]!='0'&&s[i+j]!='1') return {{},"BCD może zawierać tylko 0 i 1."}; v=v*2+s[i+j].digitValue();} if(v>9) return {{},"Niepoprawna cyfra BCD."}; decimal=mulAdd(decimal,10,v);}}
 else {const int bases[]={2,10,16,8}; int b=bases[source]; for(auto c:s){int v=QString("0123456789ABCDEF").indexOf(c); if(v<0||v>=b) return {{},"Niepoprawna liczba w wybranym systemie."}; decimal=mulAdd(decimal,b,v);}}
 QString bcd; for(auto c:decimal){ if(!bcd.isEmpty()) bcd+=' '; bcd+=QString::number(c.digitValue(),2).rightJustified(4,'0'); }
 return {{output(decimal,2),decimal,output(decimal,16),output(decimal,8),bcd},{}};
}
}
