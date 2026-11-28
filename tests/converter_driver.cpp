#include "tools.h"
#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>
int main(int argc,char **argv) {
 QCoreApplication app(argc,argv); QTextStream in(stdin),out(stdout);
 while(!in.atEnd()) { const auto request=QJsonDocument::fromJson(in.readLine().toUtf8()).object(); auto result=clockcore::convert(request.value("value").toString(),request.value("base").toInt(-1)); QJsonObject o; o["error"]=result.error; o["values"]=QJsonArray::fromStringList(result.values); out<<QJsonDocument(o).toJson(QJsonDocument::Compact)<<Qt::endl; }
}
