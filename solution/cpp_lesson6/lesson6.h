#pragma once

#include <stdio.h>

struct Point2D
{
    float x;
    float y;
};

class Shape
{
protected:
    Point2D _StartPoint;

public:
    Shape() : _StartPoint() {}
    Shape(float x, float y);
    virtual void Print();
};

class Rectangle : public Shape
{
private:
    float _Width;
    float _Height;

public:
    Rectangle(float x, float y, float w, float h);
    Rectangle(Point2D p, float w, float h);
    void Print();

};


class Circle : public Shape
{
    friend class ClassHacker;
private:
    float _Radius;

public:
    Circle(Point2D p, float r);
    void Print();
};

class ClassHacker
{
public:
    void Test(Circle* p_circle)
    {
        p_circle->_Radius = 10;
    }
};


struct B
{
    void ThisIsSimple();
    void ThisIsSimple(int x);
    void ThisIsVirtual();
};

struct C;
struct D : public B
{
    D(const C& other);
    void ThisIsSimple();
    void ThisIsSimple(int x);
    void ThisIsVirtual();
};

//void aa()
//{
//    B b;
//    D d;
//    B* p_d = &d;
//    d.B::ThisIsVirtual();
//}

struct C
{
    void ThisIsSimple();
    void ThisIsSimple(int x);
    void ThisIsVirtual();
};

