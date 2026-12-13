#include <stdio.h>
#include <string>


struct Point2D
{
    int x;
    int y;

    void do_magic()
    {
        printf("MAGIC");
    }

    Point2D operator+(Point2D other)
    {
        return { this->x + other.x, this->y + other.y };
    }
};

template<typename T>
auto tadd(T x, T y)
{
    return x + y;
}

constexpr int factorial(int n) {
    int result = 1;
    for (int i = 2; i <= n; ++i)
        result *= i;
    return result;
}

constexpr int fib(int n) {
    int a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        int tmp = a + b;
        a = b;
        b = tmp;
    }
    return a;
}

//static_assert(factorial(5) == 120);

enum { AAA = factorial(5) };

template<>
auto tadd<const char *>(const char* x, const char* y)
{
    std::string res = x;
    res += y;
    return res;
}

template<typename T>
int magic(T x)
{
    x.do_magic();
    return x;
}

#include <windows.h>
#include <vector>
#include <algorithm>

template<typename T>
void magic_test(T val)
{
    while (*val)
    {
        printf("[%d]", *val);
        val++;
    }
}


int main()
{
    std::vector<int> v{ 5, 2, 8, 1, 9, 3, 0 };

    std::vector<int>::iterator it;

    const char* p_str = "Hello!";
    
    magic_test(p_str);


    magic_test(v.begin());
    it = v.begin();

    printf("[%d]", *it);

    for (std::vector<int>::iterator ii = v.begin(); ii != v.end(); ii++)
    {
        int& i = *ii;

        printf("{%d}", i);
    }

    for (auto i : v)
    {
        printf("{%d}", i);
    }


    v[2] = 9;



    auto jjj = [](){};
   
    jjj();

    // Ascending (default behavior, but shown with a lambda for clarity)
    std::sort(v.begin(), v.end(),
        [=](int a, int b) -> int {
            printf("%s", p_str);
            return a < b;
        });

    //magic(7);
    auto abc = [](LPVOID x) -> DWORD
        { 
            return 0; 
        };


    HANDLE ooo = CreateThread(NULL, 0, [](LPVOID x) -> DWORD
        {
            printf("Hello!");
            return 0;
        }, 
        (LPVOID)11, 0, NULL);
    WaitForSingleObject(ooo, 8000);
    //int y = abc(7);

    int x = 0;
    printf("\nLESSON7: start");

    printf("\nLESSON7: %d", tadd(1, 2));
    printf("\nLESSON7: %f", tadd(1.01, 2.02));
    printf("\nLESSON7: %f", tadd(1.01f, 2.02f));
    printf("\nLESSON7: %s", tadd("hello ", "coder ").c_str());
    printf("\nLESSON7: point %d", tadd(Point2D{ 9, 8 }, Point2D{7, 6}).x);
    printf("\nLESSON7: %c", tadd('a', 'b'));


    printf("\nLESSON7: stop");
    return 0;
}