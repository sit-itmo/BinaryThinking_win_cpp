#include <windows.h>
#include <stdio.h>

#define MY_EXCEPTION_CODE 0xE0010001UL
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

static LONG ExceptionFilter(
    EXCEPTION_POINTERS* exception)
{
    const EXCEPTION_RECORD* record =
        exception->ExceptionRecord;

    const CONTEXT* context =
        exception->ContextRecord;

    printf("Code: 0x%08lX\n",
        record->ExceptionCode);

    printf("Address: %p\n",
        record->ExceptionAddress);

#ifdef _M_X64
    printf("RIP: 0x%016llX\n",
        (unsigned long long)context->Rip);

    printf("RSP: 0x%016llX\n",
        (unsigned long long)context->Rsp);
#endif

    return EXCEPTION_EXECUTE_HANDLER;
}


int test()
{
    C c;
    printf("\n%s:%d: START %x", __FUNCTION__, __LINE__, 0);
    int y = 1;

    int o = 19 / (y - 1);
    printf("\n%s:%d: END %x", __FUNCTION__, __LINE__, 0);
    return 0;
}

static BOOL ProcessFile(const char* path)
{
    HANDLE file;
    BOOL result = FALSE;

    file = CreateFileA(
        path,
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (file == INVALID_HANDLE_VALUE)
        return FALSE;

    __try
    {
        LARGE_INTEGER size;

        if (!GetFileSizeEx(file, &size))
            __leave;

        printf("Size: %lld\n", size.QuadPart);

        result = TRUE;
    }
    __finally
    {
        CloseHandle(file);
    }

    return result;
}


int main(void)
{
    printf("\n%s:%d: START %x", __FUNCTION__, __LINE__, 0);
    __try
    {
       
        printf("Before exception\n");

        test();

        printf("After exception\n");
    }
    //__except (EXCEPTION_EXECUTE_HANDLER)
    __except (ExceptionFilter(GetExceptionInformation()))
    {
        printf("Exception: 0x%08lX\n",
            GetExceptionCode());
    }
    printf("\n%s:%d: END %x", __FUNCTION__, __LINE__, 0);
    printf("Continue main\n");

    return 0;
}
