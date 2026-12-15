#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <string>

#define EDGE_VALUE     5

#define ERROR_OK      0
#define ERROR_FAILED -5

#define DECLARE_LATTER(a) \
struct a \
{ \
    a() { printf("\n>>>CREATE " #a); } \
    ~a() { printf("\n>>>DESTROY " #a); } \
};

DECLARE_LATTER(A)
DECLARE_LATTER(B)
DECLARE_LATTER(C)
DECLARE_LATTER(D)
DECLARE_LATTER(E)
DECLARE_LATTER(F)
DECLARE_LATTER(G)

struct MegaError
{
    std::string fileName;
    int line;
    int code;
    std::string comment;

    void Print()
    {
        printf("\n[ERROR:%s:%d: (code=%d) %s]", fileName.c_str(), line, code, comment.c_str());
    }

};

#define MEGA_ERROR(code, comment) MegaError{__FILE__, __LINE__, code, comment}


struct FileObj
{
    FILE* p_file;
    std::string fileName;

    FileObj(const char* p_name)
        : p_file(nullptr), fileName(p_name)
    {
        p_file = fopen(fileName.c_str(), "wt");
    }

    bool Good() const { return p_file != nullptr;  }

    ~FileObj()
    {
        if (p_file)
        {
            fclose(p_file);
            p_file = nullptr;
        }
    }

};

void func3(int x)
{
    D d;
    printf("\n%s:%d: START %x", __FUNCTION__, __LINE__, x);
    if (x > EDGE_VALUE)
    {
        E e;
        throw MEGA_ERROR(ERROR_FAILED, "too bad!!!");
        //throw "ERROR_FAILED";
        //return ERROR_FAILED;
    }
    printf("\n%s:%d: END %x", __FUNCTION__, __LINE__, x);
    //return ERROR_OK;
}

void func2(int x)
{

    C c;
    printf("\n%s:%d: START %x", __FUNCTION__, __LINE__, x);
    {
        FileObj f("Hello2.txt");
        if (f.Good())
        {
            fprintf(f.p_file, "\nCall %s:%d!", __FILE__, __LINE__);
        }
        func3(x + 1);
    }
    printf("\n%s:%d: END %x", __FUNCTION__, __LINE__, x);
    //return ERROR_OK;
}

int func1(int x)
{
    A a;
    int err = 0;
    printf("\n%s:%d: START %x", __FUNCTION__, __LINE__, x);
    try
    {
        B b;
        printf("\n%s:%d: BEFORE %x", __FUNCTION__, __LINE__, x);
        func2(x + 10);
        printf("\n%s:%d: AFTER %x", __FUNCTION__, __LINE__, x);
    }
    catch (int u)
    {
        // callback1
        printf("\n[EXCEPTION %d!]", u);
        err = u;
    }
    catch (const char* p_text)
    {
        //callback2
        printf("\n[EXCEPTION %s!]", p_text);
        throw;
        
    }
    catch (MegaError &e)
    {
        //callback2
        e.Print();

    }
    F f;
    printf("\n%s:%d: END %x", __FUNCTION__, __LINE__, x);
    return err;
}


int main()
{
    FileObj f("Hello.txt");

    if (f.Good())
    {
        fprintf(f.p_file, "\nCall %s:%d!", __FILE__, __LINE__);
    }

    int res = 0;
    printf("\nHello! START");
    res = func1(11);
    printf("\nHello! func result = %d!", res);
    printf("\nHello! END");
    return 0;
}