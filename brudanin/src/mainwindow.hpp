#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP
 
#include <QMainWindow>
 
class Canvas;
 
class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent = nullptr);
 
private:
    Canvas *m_canvas = nullptr;
};
 
#endif // MAINWINDOW_HPP
