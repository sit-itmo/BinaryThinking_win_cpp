#include <windows.h>
#include <stdio.h>

#define EDGE_VALUE     40

#define ERROR_OK      0
#define ERROR_FAILED -5


int func3(int x)
{
    printf("\n%s:%d: START %x", __FUNCTION__, __LINE__, x);
    if (x > EDGE_VALUE)
    {
        return ERROR_FAILED;
    }
    printf("\n%s:%d: END %x", __FUNCTION__, __LINE__, x);
    return ERROR_OK;
}

int func2(int x)
{
    int err = 0;
    printf("\n%s:%d: START %x", __FUNCTION__, __LINE__, x);
    err = func3(x + 1);
    if (err < 0)
    {
        return err;
    }
    printf("\n%s:%d: END %x", __FUNCTION__, __LINE__, x);
    return ERROR_OK;
}

int func1(int x)
{
    int err = 0;
    printf("\n%s:%d: START %x", __FUNCTION__, __LINE__, x);
    err = func2(x + 10);
    if (err < 0)
    {
        return err;
    }
    printf("\n%s:%d: END %x", __FUNCTION__, __LINE__, x);
    return ERROR_OK;
}


int main()
{
    int res = 0;
    printf("\nHello! START");
    res = func1(11);
    printf("\nHello! func result = %d!", res);
    printf("\nHello! END");
    return 0;
}