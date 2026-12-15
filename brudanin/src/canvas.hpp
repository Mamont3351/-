#ifndef CANVAS_HPP
#define CANVAS_HPP
 
#include <QColor>
#include <QVector>
#include <QWidget>
 
#include <memory>
#include <vector>
 
#include "shape.hpp"
 
class Canvas final : public QWidget {
public:
    enum class Tool {
        Pencil,
        Line,
        Rectangle,
        Ellipse
    };
 
    explicit Canvas(QWidget *parent = nullptr);
 
    void setTool(Tool tool);
    void setColor(const QColor &color);
    void setPenWidth(int width);
 
    void undo();
    void clearCanvas();
    bool saveImage(const QString &fileName) const;
 
protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
 
private:
    QPen currentPen() const;
    void finishShape(const QPoint &endPoint);
 
    Tool m_tool = Tool::Pencil;
    QColor m_color = Qt::black;
    int m_penWidth = 3;
 
    bool m_isDrawing = false;
    QPoint m_startPoint;
    QPoint m_currentPoint;
    QVector<QPoint> m_freehandPoints;
 
    std::vector<std::unique_ptr<Shape>> m_shapes;
};
 
#endif // CANVAS_HPP
