#include "lesson6.h"

Shape::Shape(float x, float y) : _StartPoint{ x, y } {}
void Shape::Print()
{
    printf("\n[Shape(%f, %f)]", _StartPoint.x, _StartPoint.y);
}

Rectangle::Rectangle(float x, float y, float w, float h)
    : Shape(x, y), _Width(w), _Height(h)
{ 
}

Rectangle::Rectangle(Point2D p, float w, float h)
    : Shape(p.x, p.y), _Width(w), _Height(h)
{

}
void Rectangle::Print()
{
    printf("\n[Rectangle(%f, %f, %f, %f)]", 
        _StartPoint.x, _StartPoint.y, _Width, _Height);
}


Circle::Circle(Point2D p, float r)
    : Shape(p.x, p.y), _Radius(r)
{

}

void Circle::Print()
{
    printf("\n[Circle(%f, %f, %f)]",
        _StartPoint.x, _StartPoint.y, _Radius);
}
