#ifndef SHAPE_HPP
#define SHAPE_HPP
 
#include <QPainter>
#include <QPen>
#include <QPoint>
#include <QRect>
#include <QVector>
 
// Абстрактный базовый класс графического объекта.
class Shape {
public:
    explicit Shape(const QPen &pen);
    virtual ~Shape() = default;
 
    virtual void draw(QPainter &painter) const = 0;
 
protected:
    QPen m_pen;
};
 
class LineShape final : public Shape {
public:
    LineShape(const QPoint &start, const QPoint &end, const QPen &pen);
    void draw(QPainter &painter) const override;
 
private:
    QPoint m_start;
    QPoint m_end;
};
 
class RectangleShape final : public Shape {
public:
    RectangleShape(const QRect &rect, const QPen &pen);
    void draw(QPainter &painter) const override;
 
private:
    QRect m_rect;
};
 
class EllipseShape final : public Shape {
public:
    EllipseShape(const QRect &rect, const QPen &pen);
    void draw(QPainter &painter) const override;
 
private:
    QRect m_rect;
};
 
class FreehandShape final : public Shape {
public:
    FreehandShape(const QVector<QPoint> &points, const QPen &pen);
    void draw(QPainter &painter) const override;
 
private:
    QVector<QPoint> m_points;
};
 
#endif // SHAPE_HPP
