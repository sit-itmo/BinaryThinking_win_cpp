#include <stdio.h>
#include <string>


struct Point2D
{
    int x;
    int y;

    Point2D operator+(Point2D other)
    {
        return { this->x + other.x, this->y + other.y };
    }
};


template<typename T1, typename T2>
T1 tadd(T1 x, T2 y)
{
    return x + y;
}

Point2D add(Point2D x, Point2D y)
{
    return { x.x + y.x, y.x + y.x };
}

std::string add(std::string x, std::string y)
{
    return x + y;
}


float add(float x, float y)
{
    return x + y;
}

int add(int x, int y)
{
    return x + y;
}

char add(char x, char y)
{
    return x + y;
}


int main()
{
    int x = 0;
    printf("\nLESSON7: start");

    printf("\nLESSON7: %d", tadd(1, 2));
    printf("\nLESSON7: %f", tadd(1.01, 2.02));
    printf("\nLESSON7: %f", tadd(1.01f, 2.02));
    printf("\nLESSON7: %s", tadd(std::string("hello "), "coder ").c_str());
    printf("\nLESSON7: point %d", tadd(Point2D{ 9, 8 }, Point2D{7, 6}).x);
    printf("\nLESSON7: %c", tadd('a', 'b'));


    printf("\nLESSON7: stop");
    return 0;
}