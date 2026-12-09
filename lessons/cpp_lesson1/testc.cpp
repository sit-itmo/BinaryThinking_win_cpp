#include <stdio.h>
#include <windows.h>

typedef int s32;
//#include "magic.h"

int ifib(int x)
{
    int y = 0;

    if (x < 1)
    {
        return 1;
    }
    y = fib(x - 1) + fib(x - 2);
    return y;
}

s32 fib(s32 x)
{
    s32 y = 0;
    
    if (x < 1)
    {
        return 1;
    }
    y = fib(x - 1) + fib(x - 2);
    return y;
}

int main(int argc, char* argv[])
{
    s32 c = 0;

    for (c = 0; c < 10; c++)
    {
        printf("\nFib %d = %d!", c, fib(c));
    }
    return 0;
}