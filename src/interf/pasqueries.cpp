// Queries on the PAS index: value numbers, aggregate indices, indirect PAS flags.
#include "internal.h"

extern __declspec(thread) int tls_index;

struct tagPAS { tagPAS *next; tagSYM *sym; };

// Thread-local state of the PAS index (offsets in the thread's block).
extern __declspec(thread) unsigned tls_ec48;            // the pas number the map table starts at
struct PasMapEntry {                                    // one 16-byte entry of the map table
    unsigned field_0;
    unsigned field_4;
    unsigned field_8;
    unsigned field_c;
};
extern __declspec(thread) PasMapEntry *tls_ec1c;        // the map table
extern __declspec(thread) tagPAS **tls_ebf0;            // one PAS per index
extern __declspec(thread) tagBV *tls_ecdc;              // bit vector of aggregate pas indices
extern __declspec(thread) const unsigned char *tls_ec0c; // flags of indirect pas indices
extern __declspec(thread) const unsigned char *tls_ec10; // flags of direct pas indices

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x10172410 exact
unsigned __fastcall ItfGetValueNum(unsigned pas)
{
    if (pas >= tls_ec48)
        return tls_ec1c[pas - tls_ec48].field_4;
    return 0;
}

// @ 0x100d1b90 forced 0,1,3,4,2
int __fastcall ItfIsAggregatePasIndex(unsigned pas)
{
    if (tls_ecdc) {
        if (SbvTestBit(tls_ecdc, pas))
            return 1;
    }
    return 0;
}

// @ 0x100d4360 forced 0,2,1
tagPAS *__fastcall ItfGetPas(unsigned pas)
{
    // The original reads the limit twice: once into the compare, once into the subtraction.
    if (pas >= *(volatile unsigned *)&tls_ec48)
        pas = tls_ec1c[pas - tls_ec48].field_0;
    return tls_ebf0[pas];
}

// @ 0x100e52c0 exact
unsigned char __fastcall ItfIndirPasIsFP(unsigned pas)
{
    if (pas >= *(volatile unsigned *)&tls_ec48)
        pas = tls_ec1c[pas - tls_ec48].field_0;
    return tls_ec0c[pas] == 1;
}

// @ 0x100e5280 forced 0,2,1
unsigned char __fastcall ItfIndirPasIsPtr(unsigned pas)
{
    if (pas >= *(volatile unsigned *)&tls_ec48)
        pas = tls_ec1c[pas - tls_ec48].field_0;
    return tls_ec10[pas] == 1;
}
