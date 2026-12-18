// Value numbers of the common-subexpression table: one entry per address value.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) struct CseEntry *tls_ecb4;   // the value table, 16 bytes an entry
extern __declspec(thread) unsigned tls_ecc4;           // entries used

struct CseEntry {
    unsigned char kind;
    tagSYM *sym;
    int field_8;
    int field_c;
};

unsigned __fastcall ItfCSEGetNextValNum();
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);

// @ 0x101a9840 forced 0,1,2,4,5,7,8,9,3,6
unsigned __fastcall ItfCSEGetCodeAddrVal(tagSYMBOL *sym)
{
    for (unsigned i = 1; i < tls_ecc4; i++) {
        if (tls_ecb4[i].kind == 4) {
            if ((tagSYM *)sym == tls_ecb4[i].sym)
                return i;
        }
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        tls_ecb4[n].kind = 4;
        tls_ecb4[n].sym = (tagSYM *)sym;
    }
    return n;
}

// @ 0x10194e50 forced 0,1,2,5,6,8,9,10,3,4,7
unsigned __fastcall ItfCSEGetDataAddrVal(tagSYM *sym)
{
    for (unsigned i = 1; i < tls_ecc4; i++) {
        if (tls_ecb4[i].kind == 5) {
            if (!SymCmpSym(sym, tls_ecb4[i].sym))
                return i;
        }
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        tls_ecb4[n].kind = 5;
        tls_ecb4[n].sym = sym;
    }
    return n;
}
