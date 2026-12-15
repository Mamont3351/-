#include "mainwindow.hpp"
 
#include "canvas.hpp"
 
#include <QColorDialog>
#include <QComboBox>
#include <QFileDialog>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QStatusBar>
#include <QToolBar>
 
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_canvas = new Canvas(this);
    setCentralWidget(m_canvas);
 
    QToolBar *toolbar = addToolBar("Инструменты");
    toolbar->setMovable(false);
 
    toolbar->addWidget(new QLabel(" Инструмент: ", this));
    auto *tools = new QComboBox(this);
    tools->addItems({"Карандаш", "Линия", "Прямоугольник", "Эллипс"});
    toolbar->addWidget(tools);
 
    connect(tools,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int index) {
                m_canvas->setTool(static_cast<Canvas::Tool>(index));
            });
 
    toolbar->addSeparator();
    auto *colorButton = new QPushButton("Цвет", this);
    toolbar->addWidget(colorButton);
 
    connect(colorButton, &QPushButton::clicked, this, [this]() {
        const QColor color = QColorDialog::getColor(
            Qt::black, this, "Выбор цвета");
        if (color.isValid()) {
            m_canvas->setColor(color);
        }
    });
 
    toolbar->addWidget(new QLabel(" Толщина: ", this));
    auto *width = new QSpinBox(this);
    width->setRange(1, 30);
    width->setValue(3);
    width->setSuffix(" px");
    toolbar->addWidget(width);
 
    connect(width,
            QOverload<int>::of(&QSpinBox::valueChanged),
            this,
            [this](int value) {
                m_canvas->setPenWidth(value);
            });
 
    toolbar->addSeparator();
    auto *undoButton = new QPushButton("Отменить", this);
    toolbar->addWidget(undoButton);
    connect(undoButton, &QPushButton::clicked,
            m_canvas, &Canvas::undo);
 
    auto *clearButton = new QPushButton("Очистить", this);
    toolbar->addWidget(clearButton);
    connect(clearButton, &QPushButton::clicked,
            m_canvas, &Canvas::clearCanvas);
 
    auto *saveButton = new QPushButton("Сохранить PNG", this);
    toolbar->addWidget(saveButton);
    connect(saveButton, &QPushButton::clicked, this, [this]() {
        const QString fileName = QFileDialog::getSaveFileName(
            this,
            "Сохранить изображение",
            "drawing.png",
            "PNG изображение (*.png)");
 
        if (fileName.isEmpty()) {
            return;
        }
 
        if (!m_canvas->saveImage(fileName)) {
            QMessageBox::warning(
                this, "Ошибка", "Не удалось сохранить изображение.");
        }
    });
 
    statusBar()->showMessage(
        "Выберите инструмент, цвет и толщину, затем рисуйте левой кнопкой мыши.");
}
