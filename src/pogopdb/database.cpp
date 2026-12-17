// build: /GS
#include "pogopdb.h"
#include <string.h>

extern int g_103fa248;
extern int g_102fad50;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;

extern "C" __declspec(dllimport) void __stdcall PogoDbUpdateHistory(void *h, int *p);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseModule();
extern "C" __declspec(dllimport) void __stdcall PogoDbClose();
void __fastcall PogoDumpPGUReport();

// @ 0x102164f0 open frame: the original aligns esp to 8 and addresses locals off esp directly; every aligned local here makes the compiler build a saved-ebx frame
void __fastcall PogoCloseDatabase()
{
    if (g_103fa248) {
        g_103fa248 = 0;
        if (PogoMasterFlag.value == 1) {
            char h[44];
            memset(h, 0, sizeof h);
            *(int *)(h + 0x28) = 3;
            PogoDbUpdateHistory(h, &g_102fad50);
        }
        if (PogoMasterFlag.value == 2 && PogoIncrementalAllowed.value)
            PogoDumpPGUReport();
        PogoDbCloseModule();
        PogoDbClose();
    }
}
