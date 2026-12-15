#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>

#include <windows.h>
#if !defined(_M_X64)
#error Windows x64 MSVC required
#endif

#define PVM_ADD 1u
#define PVM_XOR 2u
#define PVM_INSTRUCTION_SIZE 4u

extern uint64_t PvmMixed(uint64_t value);
extern const unsigned char PvmAddSite[4];
extern const unsigned char PvmXorSite[4];

/* Decode only explicitly declared instruction sites. */
static int PvmExecute(uintptr_t ip, uint64_t* rax)
{
    const unsigned char* instruction;
    if (ip == (uintptr_t)PvmAddSite)
        instruction = PvmAddSite;
    else if (ip == (uintptr_t)PvmXorSite)
        instruction = PvmXorSite;
    else
        return 0;

    if (instruction[0] != 0x0F || instruction[1] != 0x0B)
        return 0;

    switch (instruction[2])
    {
    case PVM_ADD:
        *rax += instruction[3];
        return 1;
    case PVM_XOR:
        *rax ^= instruction[3];
        return 1;
    default:
        return 0;
    }
}

static LONG CALLBACK PvmExceptionHandler(EXCEPTION_POINTERS* exception)
{
    CONTEXT* context = exception->ContextRecord;
    const EXCEPTION_RECORD* record = exception->ExceptionRecord;
    uint64_t rax = context->Rax;

    if (record->ExceptionCode != EXCEPTION_ILLEGAL_INSTRUCTION ||
        (record->ExceptionFlags & EXCEPTION_NONCONTINUABLE) ||
        (uintptr_t)record->ExceptionAddress != (uintptr_t)context->Rip ||
        !PvmExecute((uintptr_t)context->Rip, &rax))
        return EXCEPTION_CONTINUE_SEARCH;

    context->Rax = rax;
    context->Rip += PVM_INSTRUCTION_SIZE;
    return EXCEPTION_CONTINUE_EXECUTION;
}

int main(void)
{
    unsigned int index;
    int status = 0;
    const uint64_t values[] = {5, 0, 1, 100, UINT64_MAX};
    PVOID handler = AddVectoredExceptionHandler(1, PvmExceptionHandler);
    if (handler == NULL)
        return 1;

    for (index = 0; index < sizeof(values) / sizeof(values[0]); ++index)
    {
        uint64_t x = values[index];
        uint64_t expected = (((x + 3 + 7) * 3) ^ UINT64_C(0x12)) - 1;
        uint64_t result = PvmMixed(x);
        printf("x=%" PRIu64 " result=%" PRIu64 " expected=%" PRIu64 " %s\n",
            x, result, expected, result == expected ? "OK" : "FAIL");
        if (result != expected)
            status = 1;
    }

    if (!RemoveVectoredExceptionHandler(handler))
        status = 1;
    return status;
}
