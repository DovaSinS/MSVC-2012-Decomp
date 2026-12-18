// Printing floating-point data in the emitted listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4c10 open schedule: the build uses cmp ecx,0x1004 where the original uses sub ecx,0x1004 (one opcode byte)
void __fastcall WvmMdPrintFloatObject(int kind, char *data, long count)
{
    if (kind != 0x1004) {
        do {
            tls_98a0 = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tls_98a0 += LiPrint(g_1003ae6c);
            LiSetColumn(16);
            tls_98a0 += LiPrint(g_1003aec4, *(double *)data);
        } while (--count);
    } else {
        do {
            tls_98a0 = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tls_98a0 += LiPrint(g_1003aebc);
            LiSetColumn(16);
            tls_98a0 += LiPrint(g_1003aec4, *(float *)data);
        } while (--count);
    }
}
