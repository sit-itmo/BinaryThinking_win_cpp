#include <stdio.h>


class B1 {};
class B2 {};
class B3 {};


class A : public B1, public B2
{ };

class X : public A
{
};


// literals: "abc", 6 + 8,...
// static_cast
// static_assert
// enum
// typedef
// auto
// #include, #define, #ifdef
// create automatic function names (for lambdas)
// consexpr
// templates
// using
// sizeof
// select function overload


template<typename ToCheck, typename MayBeBase>
class IS_INHERIT
{
    typedef int Positive;
    typedef struct { Positive _[2]; } Negative;

    static Positive check(MayBeBase*);
    static Negative check(...);

public:
    enum {VALUE = sizeof(check((ToCheck*)0)) == sizeof(Positive) };
};



struct XXX
{
    int y = 0;

    XXX(int _y) : y(_y) {};

    virtual int operator()(const char* p_tag)
    {
        printf("%s = %d", p_tag, y);
        return 10;
    }

};
struct XXX2 : public XXX
{
    int z = 0;

    XXX2(int _y, int _z) : XXX(_y), z(_z) {};

    int operator()(const char* p_tag) override
    {
        printf("AAAAAA %s = %d", p_tag, y);
        return 10;
    }

};



int main()
{
    XXX2 x(99, 88);
    XXX* p_x = &x;
    
    (*p_x)("Hello!");


    constexpr int val = IS_INHERIT<X, B3>::VALUE; // X is inherit B2
    constexpr int val2 = IS_INHERIT<X, B2>::VALUE; // X is inherit B2
    printf("IS_INHERIT=%d", val);
}

#if 0
MyClass* obj = OGRE_NEW MyClass();
new (__FILE__, __LINE__, __FUNCTION__) MyClass()

void* operator new(size_t sz, const char* file, int line, const char* func) {
    return Alloc::allocateBytes(sz, file, line, func);
}

#endif