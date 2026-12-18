// Building the per-index PAS lists from the auxiliary symbol sets.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;
extern __declspec(thread) unsigned tls_ebc4;
extern __declspec(thread) unsigned tls_ebd0;
extern __declspec(thread) void *tls_ebc8;
extern __declspec(thread) void *tls_ebf8;
extern __declspec(thread) void *tls_ebf4;

void *__fastcall getmem(unsigned pool, unsigned bytes);
void __fastcall BuildPASListForIndex(unsigned index, unsigned next);

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 g_100013b4[];

// @ 0x10052670 open regalloc: the original holds the tuple count in ebx and the slot count in a stack slot, computes the allocation size with `shr eax,2 / lea edx,[ebx+1] / add edx,eax` and calls getmem(0, ...) with ecx zero and the byte count in edx; this build keeps the values in different registers and has an extra `i < numPAS` guard. The bit-mask test over tls_ebf8 is also ordered differently.
void __fastcall BuildPASLists()
{
    unsigned count = tls_ebc4;
    unsigned numPAS = tls_ec48;
    unsigned slots = count + (count >> 2);
    tls_ebd0 = slots;
    void *table = getmem(0, slots * 4);
    tls_ebc8 = table;
    if (count < 1)
        return;
    for (unsigned i = 1; i <= count; i++) {
        if (i < numPAS && ((unsigned *)tls_ebf4)[i]) {
            BuildPASListForIndex(i, i + 1);
        }
    }
}
