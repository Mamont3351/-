#include "shape.hpp"
 
Shape::Shape(const QPen &pen)
    : m_pen(pen)
{
}
 
LineShape::LineShape(const QPoint &start, const QPoint &end, const QPen &pen)
    : Shape(pen), m_start(start), m_end(end)
{
}
 
void LineShape::draw(QPainter &painter) const
{
    painter.setPen(m_pen);
    painter.drawLine(m_start, m_end);
}
 
RectangleShape::RectangleShape(const QRect &rect, const QPen &pen)
    : Shape(pen), m_rect(rect.normalized())
{
}
 
void RectangleShape::draw(QPainter &painter) const
{
    painter.setPen(m_pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(m_rect);
}
 
EllipseShape::EllipseShape(const QRect &rect, const QPen &pen)
    : Shape(pen), m_rect(rect.normalized())
{
}
 
void EllipseShape::draw(QPainter &painter) const
{
    painter.setPen(m_pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(m_rect);
}
 
FreehandShape::FreehandShape(const QVector<QPoint> &points, const QPen &pen)
    : Shape(pen), m_points(points)
{
}
 
void FreehandShape::draw(QPainter &painter) const
{
    if (m_points.isEmpty()) {
        return;
    }
 
    painter.setPen(m_pen);
    if (m_points.size() == 1) {
        painter.drawPoint(m_points.first());
        return;
    }
 
    for (qsizetype i = 1; i < m_points.size(); ++i) {
        painter.drawLine(m_points.at(i - 1), m_points.at(i));
    }
}
