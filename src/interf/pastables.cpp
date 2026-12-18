// Building the PAS type tables (interf.obj).
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;
extern __declspec(thread) struct PasTypeEntry *tls_ec04;
extern __declspec(thread) unsigned char *tls_ec0c;
extern __declspec(thread) unsigned char *tls_ec10;

struct PasTypeEntry {
    tagSYM *sym;
    int field_4;
    int field_8;
    int field_c;
};

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10052730 open regalloc: the original keeps the thread block in esi and the entry cursor in ebx, with the type mask split across eax and edx; this build uses a different cursor and orders the two table fills differently
void __fastcall BuildPasTypeTables()
{
    tls_ec0c = (unsigned char *)getmem(8, tls_ec48 * 4);
    tls_ec10 = (unsigned char *)getmem(8, tls_ec48 * 4);
    for (unsigned i = 0; i < tls_ec48; i++) {
        unsigned mask = 0;
        PasTypeEntry *e = tls_ec04[i].sym ? &tls_ec04[i] : 0;
        while (e) {
            mask |= 1u << (e->field_4 & 0x3f);
            e = (PasTypeEntry *)e->field_c;
        }
        tls_ec0c[i] = (unsigned char)mask;
        tls_ec10[i] = (unsigned char)(mask >> 8);
    }
}
