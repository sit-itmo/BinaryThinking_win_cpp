#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int magic(int arg)
{
    printf("\nThis is magic!");
    printf("\n[%d]", arg);
    //while (1);
    return 0;
}

int test(const char* p_buf, int arg)
{
    char local[32] = { 0 };
    FILE* p_file = fopen("overflow.log", "wt+");

    sprintf(local, "This is arg %d: %s", arg, p_buf);
    fprintf(p_file, "%s", local);

    printf("[Good thing!]");
    fclose(p_file);
    return 0;
}

char xxxbuf[1024];
int main(int argc, char *argv[])
{
    printf("\nOVERFLOW: BEFORE 0x%08x....\n", magic);
    //printf("\nGive me a data:");
    //scanf("%s", xxxbuf);
    //printf("[%x %x %x %x]", argv[1][21], argv[1][22], argv[1][23], argv[1][24]);
    //(<nul set /p "=TESTAAAAAAAAAAAAABBBB" & type ..\addr.bin & echo.) | overflow.exe
    //test(argv[1], argc);
    //test(xxxbuf, argc);
           
    
    //0x004112df
    test("TESTAAAAAAAAAAAAABBBB\xdf\x12\x01\x01\xdf\x12\x01\x01\x01\xca\x9a\x3b\\AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA", 8);
    //test("TESTAAAAAAAAAAAAABBBB\xdf\x12\x41", 8);
    printf("\nOVERFLOW: AFTER.....\n");
    return 0;
}