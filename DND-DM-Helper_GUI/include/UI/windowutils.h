#ifndef WINDOWUTILS_H
#define WINDOWUTILS_H

#include <QWidget>
#include <yaml-cpp/yaml.h>

class windowutils
{
public:
    int Window_center_position;
    static void savePos(QWidget* w);
    static void restorePos(QWidget* w);
};

extern windowutils windowutils;

#endif // WINDOWUTILS_H
