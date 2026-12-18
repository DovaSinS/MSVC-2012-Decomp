// Target-specific scheduling: initialisation of the scheduler's per-thread tables.
#include "symtab.h"

extern int tls_index;
extern __declspec(thread) short tls_11c00[0x4f5 * 6];
extern __declspec(thread) short tls_11c3c;
extern __declspec(thread) short tls_11c3e;
extern __declspec(thread) short tls_11c40;
extern __declspec(thread) short tls_11c42;
extern __declspec(thread) short tls_11c48;
extern __declspec(thread) int tls_11c4c;
extern __declspec(thread) void *tls_11cb4;
extern __declspec(thread) void *tls_11c44;
extern __declspec(thread) int tls_11450;
extern __declspec(thread) void *tls_1140c;

extern const short g_1001080c[];
extern const short g_1000657c[];
extern const short g_10009fc4[];
extern char g_10006194[];
extern char g_10021cac[];

struct Pair16 { short first, second; };
extern const Pair16 g_10016310[];

extern const void *OpSchedInfoK8;
extern const void *OpSchedInfoAtom;
extern void __fastcall SchmdGetK8FuncUnit();
extern void __fastcall SchAtomGetFuncUnit();

// @ 0x10191ec0 open regalloc: the original keeps the thread block in ecx throughout and the loop index in esi, with the source table indexed by idx*5+i as a dword-strided array; ours spills the thread pointer into ebx/esi/edi and strength-reduces the index to idx*20, and merges the three small table lookups differently.
void __fastcall SchmdInitialize(tagFUNC *func)
{
    tls_11c48 = 0;
    if (tls_850->flags_398 & 0x40)
        tls_11c48 = 1;
    short idx = tls_11c48;
    tls_11c3c = g_1001080c[idx];
    tls_11c3e = g_1000657c[idx];
    tls_11c40 = g_10009fc4[idx];
    tls_11c42 = 0;
    tls_1140c = tls_11450 ? &g_10021cac[idx * 0x12] : &g_10006194[idx * 0x12];
    for (int i = 0; i < tls_11c40; i++) {
        int n = idx * 5 + i;
        tls_11c00[i * 6 + 0] = g_10016310[n].first;
        tls_11c00[i * 6 + 1] = g_10016310[n].second;
        tls_11c00[i * 6 + 2] = 0;
        *(int *)&tls_11c00[i * 6 + 3] = 0;
    }
    tls_11c4c = 0;
    if (tls_850->flags_398 & 0x40) {
        tls_11cb4 = (void *)OpSchedInfoAtom;
        tls_11c44 = (void *)SchAtomGetFuncUnit;
    } else {
        tls_11cb4 = (void *)OpSchedInfoK8;
        tls_11c44 = (void *)SchmdGetK8FuncUnit;
    }
}
