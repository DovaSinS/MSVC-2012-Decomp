#include "pogopdb.h"

extern __declspec(dllimport) unsigned int __stdcall PogoDbGetDllVersion();
extern "C" __declspec(noreturn) void __cdecl fatal(unsigned int code);
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletely;
extern unsigned int *g_103fa248;

// @ 0x10217050 open other: the 566-byte PogoOpenDatabase has many interleaved paths (version check, header read, LTCG, history, vcall targets); more source reconstruction needed
void __fastcall PogoOpenDatabase(unsigned short *a, unsigned short *b)
{
    if (PogoDbGetDllVersion() != 0x2b)
        fatal(0x135);
    if (*g_103fa248)
        return;
    if (PogoDisableCompletely.value)
        return;
    PogoMasterFlag.value = 0;
}

// @ 0x102165c0 open other: the 2376-byte PogoDumpPGUReport mixes x87 arithmetic with six stack buffers and wchar path handling; more source reconstruction needed
void __fastcall PogoDumpPGUReport()
{
}
