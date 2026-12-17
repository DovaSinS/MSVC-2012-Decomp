// Symbol-id to SSR map construction (pogocg.obj).
#include "pogocg.h"

// @ 0x10207fd0 open regalloc: original caches imp__PogoDbGetSymtabRecord in ebx and uses ebx=i, edi=count, esi=id; ours calls the import thunk each time and assigns i=edi, count=ebx; 243 vs 274 bytes
unsigned long __fastcall PogoCgBuildPogoSymIdToSsrMap()
{
    unsigned count = 0;
    unsigned prime = PogoDbGetSymbolHashPrime();
    unsigned i = 0;
    while (i < prime) {
        unsigned id = *(unsigned *)PogoDbGetSymtabRecord(i);
        if (id) {
            void *rec = PogoDbGetSymtabRecord(id);
            if (!*(unsigned *)((char *)PogoDbGetSymtabRecord(id+1)+4) && !*(unsigned *)rec)
                count++;
        }
        i++;
    }
    g_103fa21c = (unsigned *)getmem(count * 4, 4);
    tls_dd24 = Eentry_list.value;
    unsigned n = 0;
    while (tls_dd24) {
        tagSYMBOL *sym = tls_dd24;
        tagSYMBOL *fn = PogoLocateFunction(sym, 0, (char *)sym->field_8);
        if (fn) {
            unsigned off = (*(unsigned *)((char *)fn+0x34) - PogoDbGetSymbolHashPrime()) >> 2;
            tagSYMBOL *other = (tagSYMBOL *)g_103fa21c[off];
            if (other) {
                *(unsigned *)((char *)other->field_8+0xfc) |= 0x10000;
                *(unsigned *)((char *)sym->field_8+0xfc) |= 0x10000;
            }
            g_103fa21c[off] = (unsigned)sym;
        }
        n++;
        PogoDbCloseFunction();
        tls_dd24 = sym->field_80;
    }
    return n;
}
