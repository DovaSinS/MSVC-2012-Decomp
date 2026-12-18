// Offsets between two places of the PAS map table.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;            // the pas number the map table starts at
struct PasWord {                                        // the map table is walked in 8-byte words, two to an entry
    unsigned lo;
    unsigned hi;
};
extern __declspec(thread) PasWord *tls_ec1c;            // the map table

// @ 0x101554d0 forced 0,1,8,2,3,4,6,7,5
int ItfPasInterferenceOffset(unsigned a, unsigned b, int before, int after, long *offset)
{
    unsigned base = tls_ec48;
    if (a < base)
        return 0;
    if (b < base)
        return 0;
    PasWord *table = tls_ec1c;
    unsigned sa = (a - base) * 2;
    unsigned sb = (b - base) * 2;
    if (table[sa].hi != table[sb].hi)
        return 0;
    int x = table[sa + 1].hi;
    int y = table[sb + 1].hi;
    *offset = x < y ? y - x - before + 1 : y - x + after - 1;
    return 2;

}
