#include "music.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    music w;
    w.show();
    return QApplication::exec();
}
