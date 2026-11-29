#include "tools.h"
#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <iostream>
#include <string>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
int main(int argc,char **argv) {
 QCoreApplication app(argc,argv);
#ifdef _WIN32
 _setmode(_fileno(stdin), _O_BINARY);
 _setmode(_fileno(stdout), _O_BINARY);
#endif
 std::string line;
 while(std::getline(std::cin,line)) {
  const auto request=QJsonDocument::fromJson(QByteArray::fromStdString(line)).object();
  const auto result=clockcore::convert(request.value("value").toString(),request.value("base").toInt(-1));
  QJsonObject response;response["error"]=result.error;response["values"]=QJsonArray::fromStringList(result.values);
  const auto bytes=QJsonDocument(response).toJson(QJsonDocument::Compact);
  std::cout.write(bytes.constData(),bytes.size());std::cout.put('\n');
 }
}
