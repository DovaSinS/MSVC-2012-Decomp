// Order-list initialization (pogocg.obj).
#include "pogocg.h"

// @ 0x10209330 open regalloc: original assigns ebx=0 at entry and uses it for mov [PogoStaInstLiveCount]/[g_103fa20c]/[+0xdf], ours folds zeros to `and dword [..],0`; 277 vs 276 bytes
void __fastcall PogoCgInitOrderList()
{
    unsigned zero = 0;
    PogoStaInstLiveCount.value = zero;
    if (PogoPagePacker.value != zero)
        return;
    tagFUNC *fn = (tagFUNC *)g_103fa244;
    unsigned n = *(unsigned *)((char *)fn+0x3c) + 1;
    g_103fa208 = n;
    g_103fa204 = (unsigned *)getmem(n * 4, 5);
    g_103fa20c = zero;
    tagCALLGRAPHNODE *node = CGnodes.value;
    if (node) {
        for (; node; node = node->next) {
            if (*(unsigned char *)((char *)node+0xfe) & 1)
                continue;
            tagSYMBOL *sym = node->sym;
            tagSYMBOL *found = PogoLocateFunction(sym, 0, (char *)sym->field_8);
            if (!found) {
                *(unsigned *)((char *)node+0xbf) &= 0;
                continue;
            }
            if (FPogoSkipPGOPT != 0) {
                tagSYMBOL *t = tls_10814;
                unsigned short w = *(unsigned short *)((char *)t+0x18);
                *(unsigned *)((char *)node+0xbf) = w;
                void *p = *(void **)((char *)t+0x44);
                *(unsigned *)((char *)node+0xdb) = (unsigned)p;
            } else {
                unsigned d = *(unsigned *)((char *)node+0xbf);
                if (d != 0) {
                    unsigned a = *(unsigned *)((char *)node+0xdb);
                    _InterlockedExchangeAdd((volatile long *)&PogoStaInstLiveCount.value, a);
                    if (d > g_103fa20c) {
                        g_103fa20c = d;
                        PogoCgAddToOrderList(node->sym, d);
                    }
                }
            }
            PogoDbCloseFunction();
        }
        unsigned i = 1;
        for (; i <= g_103fa20c; i++) {
            unsigned *slot = (unsigned *)g_103fa204[i];
            *(unsigned *)((char *)slot+0xdf) = zero;
        }
    }
    g_103fa210 = zero;
    g_103fa214 = zero;
}
