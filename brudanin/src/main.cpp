#include <QApplication>
 
#include "mainwindow.hpp"
 
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("SimplePaint");
 
    MainWindow window;
    window.setWindowTitle("Простой графический редактор");
    window.resize(1100, 720);
    window.show();
 
    return app.exec();
}
