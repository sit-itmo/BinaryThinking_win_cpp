#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>


FILE* g_LogFile = NULL;

void LogOpen()
{                                                                   
    if (g_LogFile == NULL)
    {
        g_LogFile = fopen("MainLog.txt", "wt");
    }
}

void LogPrint(const char *p_message)
{
    LogOpen();
    fprintf(g_LogFile, "\n%d: %s", __LINE__, p_message);
}

void LogClose()
{
    if (g_LogFile != NULL)
    {
        fclose(g_LogFile);
    }
}


void stack_set_32(void* p_stackTop, int offset, unsigned int value)
{
    memcpy((char*)p_stackTop - offset, &value, sizeof(value));
}

void stack_set_ptr(void* p_stackTop, int offset, void * value)
{
    memcpy((char*)p_stackTop - offset, &value, sizeof(value));
}

void stack_set_string(void* p_stackTop, int offset, const char *value)
{
    memcpy((char*)p_stackTop - offset, value, strlen(value) + 1);
}

void stack_set_buf(void* p_stackTop, int offset, const char* buf, int bufSize)
{
    memcpy((char*)p_stackTop - offset, buf, bufSize);
}

int code_get_addr(void* p_addr)
{
    unsigned int addr_val = (unsigned int)p_addr;
    if (*(unsigned char*)p_addr == (unsigned char)0xE9)
    {
        addr_val = addr_val + 5 + *(int*)((char*)p_addr + 1);
    }
    return addr_val;
}

int gadget_get_addr(int addr)
{
    HMODULE module = GetModuleHandleW(L"kernel32.dll");
    if (module == NULL)
    {
        return 0;
    }

    uintptr_t imageBase = 0x10000000;
    uintptr_t runtimeBase = (uintptr_t)module;
    uintptr_t rva = addr - imageBase;
    uintptr_t address = runtimeBase + rva;
    printf("ImageBase:   %p\n", (void*)imageBase);
    printf("RuntimeBase: %p\n", (void*)runtimeBase);
    printf("RVA:         %p\n", (void*)rva);
    printf("Address:     %p\n", (void*)address);
    return address;
}

typedef struct
{
    unsigned int edi;
    unsigned int esi;
    unsigned int ebp;
    unsigned int esp_ignored;
    unsigned int ebx;
    unsigned int edx;
    unsigned int ecx;
    unsigned int eax;
} PopadContext;

void CallRopMagic()
{
    // 1. Allocate Stack
    // 2. Setup Stack
    // 3. Switch stack
    // 4. Return
    const int stack_size = 0x100000;
    int* p_stack = (int*)malloc(stack_size);
    int* p_stack_top = p_stack + stack_size / sizeof(*p_stack);

    stack_set_32(p_stack_top, 4, 0xDEADBEAF);
#if 0
    stack_set_string(p_stack_top, 10000, "wt");
    stack_set_string(p_stack_top, 10010, "a.txt");
    
    stack_set_ptr(p_stack_top,  92, (char*)p_stack_top - 10000);
    stack_set_ptr(p_stack_top,  96, (char*)p_stack_top - 10010);
    stack_set_32(p_stack_top, 100, code_get_addr(LogOpen) + 39);
    //stack_set_32(p_stack_top, 100, (unsigned int)LogOpen);

    stack_set_32(p_stack_top, 92 - 4,  0); // edi
    stack_set_32(p_stack_top, 92 - 8,  0); // esi
    stack_set_32(p_stack_top, 92 - 12, 0); // ebx   
    enum {
        stack_setup_size = 100,
    };
#endif

    // TO serach gadgets:
    /*
     py -m pip install ROPgadget
     py -c "import ropgadget; ropgadget.main()" --binary "$env:windir\SysWOW64\kernel32.dll" > gadgets.txt
     Select-String -Path gadgets.txt -Pattern '\b(popad|popal)\s*;\s*ret\b'
     Select-String gadgets.txt -Pattern '\bcall\s+e(ax|bx|cx|dx|si|di|bp|sp)\b'
     py -c "import ropgadget; ropgadget.main()" `
        --binary "$env:windir\SysWOW64\kernel32.dll" `
        --multibr --depth 20 --nojop --nosys |
        Select-String '\bcall\s+e(ax|bx|cx|dx|si|di|bp|sp)\s*;.*\bret\b' > gadgets_call.txt
    */
    
    int message_box_addr = code_get_addr(MessageBoxA);
    //0x10068e29 : popal ; pop eax ; pop ebp ; ret 8
    int popall_addr = gadget_get_addr(0x10068e29);
    //0x1001e41E : call esi ; pop esi ; pop ebp ; ret
    int call_addr = gadget_get_addr(0x1001e41E);

    //0x1006a655 :  mov esp, ebp ; pop ebp ; ret
    int exit_addr = gadget_get_addr(0x1006a655);

    
    // //MessageBoxA(NULL, "Mega text from ROP", "ROPROPROP", MB_OK);
    // 00471700 6A 00                push        0
    // 00471702 68 C0 6B 47 00       push        offset string "ROPROPROP" (0476BC0h)
    // 00471707 68 A8 6C 47 00       push        offset string "Mega text from ROP" (0476CA8h)
    // 0047170C 6A 00                push        0
    // 0047170E FF 15 68 90 47 00    call        dword ptr[__imp__MessageBoxA@16 (0479068h)]
    // 00471714 90                   nop

    stack_set_string(p_stack_top, 100, "ROPROPROP");
    stack_set_string(p_stack_top, 200, "Mega text from ROP");


    PopadContext regs = {
        0,
        message_box_addr,
        0, 0, 0, 0, 0
    };

    stack_set_32(p_stack_top, 1000, popall_addr);
    stack_set_buf(p_stack_top, 1000 - 4, (const char *)& regs, sizeof(regs));
    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 4, 0);
    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 8, 0);
    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 12, call_addr);
    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 16, 0);
    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 20, 0);

    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 24, 0);
    stack_set_ptr(p_stack_top, 1000 - sizeof(regs) - 28, (char*)p_stack_top - 200);
    stack_set_ptr(p_stack_top, 1000 - sizeof(regs) - 32, (char*)p_stack_top - 100);
    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 36, 0);

    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 40, 0);
    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 44, 0); // esp
    stack_set_32(p_stack_top, 1000 - sizeof(regs) - 48, exit_addr);

    enum {
        stack_setup_size = 1000,
        stack_esp_delta = sizeof(regs) + 44,
    };
    __asm
    {
        push done
        push ebp
        mov eax, esp

        mov esp, p_stack_top
        sub esp, stack_setup_size
        
        mov ebp, eax

        mov [esp + stack_esp_delta], eax // original ESP
        mov eax, [esp]
        add esp, 4
        jmp eax
        done:
        nop
    }

}


int main()
{
    printf("\nROP: START");
    CallRopMagic();
    printf("\nROP: END");
    return 0;
}
