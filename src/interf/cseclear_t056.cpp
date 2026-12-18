// Clearing the CSE value table after a store or call changes what values mean.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) struct CseEntry *tls_ecb4;
extern __declspec(thread) unsigned tls_ecc4;

struct CseEntry {
    unsigned char kind;                // +0
    char pad_1[3];
    int field_4;
    Tuple *tuple;                      // +8
    int field_c;
};

void __fastcall ItfCSEClearSymValueInfo(tagSYM *sym, Tuple *t, unsigned kind);
int __fastcall ItfIsMemberOfPas(tagSYM *sym, unsigned pas);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
unsigned char __fastcall ItfIndirPasIsPtr(unsigned pas);
unsigned char __fastcall ItfIndirPasIsFP(unsigned pas);

// The body is semantically the original's. The register allocator keeps the TLS base in edi and reloads the table
// into edx after each call, where the original spills the TLS base to [ebp-0xc] and keeps the table in edi. Hoisting the
// table, using an element pointer, or dropping the local pointer all changed the shape but not that decision.
// @ 0x100e4ed0 open regalloc: the original keeps the CSE table in edi and spills the TLS base, this build does the reverse
void __fastcall ItfCSEClearInfo(tagSYM *sym, Tuple *t, unsigned kind)
{
    ItfCSEClearSymValueInfo(sym, t, kind);
    for (unsigned i = 1; i < tls_ecc4; i++) {
        if (tls_ecb4[i].kind == 6) {
            if (sym && !ItfIsMemberOfPas(sym, (unsigned)tls_ecb4[i].tuple->field_28))
                continue;
            if (t && !ItfPartialInterf(t, tls_ecb4[i].tuple))
                continue;
            if (ItfIndirPasIsPtr((unsigned)tls_ecb4[i].tuple->field_28) && kind == 2)
                continue;
            if (ItfIndirPasIsFP((unsigned)tls_ecb4[i].tuple->field_28) && kind == 1)
                continue;
            tls_ecb4[i].kind = 0;
        }
    }
}
