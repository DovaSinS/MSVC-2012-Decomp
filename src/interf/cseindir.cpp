// Value numbers of indirect memory references in the common-subexpression table.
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

// @ 0x1018b0d0 forced 0,1,2,6,7,9,10,11,12,3,4,8,5
unsigned __fastcall ItfCSEGetIndirVal(unsigned a, Tuple *t)
{
    for (unsigned i = 1; i < tls_ecc4; i++) {
        if (tls_ecb4[i].kind == 6) {
            if ((tagSYM *)a == tls_ecb4[i].sym &&
                t->type.bits == ((Tuple *)tls_ecb4[i].field_8)->type.bits)
                return i;
        }
    }
    unsigned n = ItfCSEGetNextValNum();
    if (n) {
        tls_ecb4[n].kind = 6;
        tls_ecb4[n].sym = (tagSYM *)a;
        tls_ecb4[n].field_8 = (int)t;
    }
    return n;
}
