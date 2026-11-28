#pragma once
#include <QStringList>
struct CliOptions { bool print=false,json=false,help=false; QString mode,theme,zone,view,error; };
CliOptions parseCli(const QStringList &args);
QString renderCli(const CliOptions &options);
