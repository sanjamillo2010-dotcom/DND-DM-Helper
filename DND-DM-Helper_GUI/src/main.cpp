#include "../include/NPC/NPC.h"
#include "../include/UI/widget.h"
#include "../include/UI/mainmenu.h"
#include <QApplication>
#include <QFile>
#include <yaml-cpp/yaml.h>
#include <qsettings.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QFile styleFile("style.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        a.setStyleSheet(styleFile.readAll());
        styleFile.close();
    }

    MainMenu w;
    w.show();
    return a.exec();
}
