#include "canvas.hpp"
 
#include <QImage>
#include <QMouseEvent>
#include <QPainter>
 
Canvas::Canvas(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(500, 350);
    setMouseTracking(true);
    setAutoFillBackground(true);
}
 
void Canvas::setTool(Tool tool)
{
    m_tool = tool;
}
 
void Canvas::setColor(const QColor &color)
{
    if (color.isValid()) {
        m_color = color;
    }
}
 
void Canvas::setPenWidth(int width)
{
    m_penWidth = qBound(1, width, 30);
}
 
QPen Canvas::currentPen() const
{
    return QPen(m_color, m_penWidth, Qt::SolidLine,
                Qt::RoundCap, Qt::RoundJoin);
}
 
void Canvas::undo()
{
    if (!m_shapes.empty()) {
        m_shapes.pop_back();
        update();
    }
}
 
void Canvas::clearCanvas()
{
    m_shapes.clear();
    m_isDrawing = false;
    m_freehandPoints.clear();
    update();
}
 
bool Canvas::saveImage(const QString &fileName) const
{
    if (fileName.isEmpty()) {
        return false;
    }
 
    QImage image(size(), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
 
    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    for (const auto &shape : m_shapes) {
        shape->draw(painter);
    }
    painter.end();
 
    return image.save(fileName);
}
 
void Canvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
 
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);
 
    for (const auto &shape : m_shapes) {
        shape->draw(painter);
    }
 
    if (!m_isDrawing) {
        return;
    }
 
    painter.setPen(currentPen());
    const QRect currentRect(m_startPoint, m_currentPoint);
 
    switch (m_tool) {
    case Tool::Pencil:
        if (m_freehandPoints.size() == 1) {
            painter.drawPoint(m_freehandPoints.first());
        }
        for (qsizetype i = 1; i < m_freehandPoints.size(); ++i) {
            painter.drawLine(m_freehandPoints.at(i - 1),
                             m_freehandPoints.at(i));
        }
        break;
    case Tool::Line:
        painter.drawLine(m_startPoint, m_currentPoint);
        break;
    case Tool::Rectangle:
        painter.drawRect(currentRect.normalized());
        break;
    case Tool::Ellipse:
        painter.drawEllipse(currentRect.normalized());
        break;
    }
}
 
void Canvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) {
        return;
    }
 
    m_isDrawing = true;
    m_startPoint = event->position().toPoint();
    m_currentPoint = m_startPoint;
    m_freehandPoints.clear();
 
    if (m_tool == Tool::Pencil) {
        m_freehandPoints.append(m_startPoint);
    }
 
    update();
}
 
void Canvas::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_isDrawing) {
        return;
    }
 
    m_currentPoint = event->position().toPoint();
    if (m_tool == Tool::Pencil) {
        m_freehandPoints.append(m_currentPoint);
    }
 
    update();
}
 
void Canvas::finishShape(const QPoint &endPoint)
{
    const QPen pen = currentPen();
 
    switch (m_tool) {
    case Tool::Pencil:
        if (!m_freehandPoints.isEmpty()) {
            m_shapes.push_back(
                std::make_unique<FreehandShape>(m_freehandPoints, pen));
        }
        break;
    case Tool::Line:
        m_shapes.push_back(
            std::make_unique<LineShape>(m_startPoint, endPoint, pen));
        break;
    case Tool::Rectangle:
        m_shapes.push_back(std::make_unique<RectangleShape>(
            QRect(m_startPoint, endPoint).normalized(), pen));
        break;
    case Tool::Ellipse:
        m_shapes.push_back(std::make_unique<EllipseShape>(
            QRect(m_startPoint, endPoint).normalized(), pen));
        break;
    }
}
 
void Canvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || !m_isDrawing) {
        return;
    }
 
    m_currentPoint = event->position().toPoint();
    if (m_tool == Tool::Pencil) {
        m_freehandPoints.append(m_currentPoint);
    }
 
    finishShape(m_currentPoint);
    m_isDrawing = false;
    m_freehandPoints.clear();
    update();
}
