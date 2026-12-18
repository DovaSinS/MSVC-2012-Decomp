// Making a new value of a PAS.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;            // the pas number the map table starts at
struct PasWord {                                        // the map table is walked in 8-byte words, two to an entry
    unsigned lo;
    unsigned hi;
};
extern __declspec(thread) PasWord *tls_ec1c;            // the map table
extern __declspec(thread) unsigned tls_ec9c;            // counter of the values made

unsigned ItfNewPASAux(unsigned counter, unsigned a, unsigned b, unsigned c, unsigned d, unsigned e);

// @ 0x10172510 open regalloc: same instructions but the original keeps the pas in the index register and a copy of it in eax; here it is the other way round
unsigned ItfNewValuePas(unsigned pas)
{
    if (pas >= tls_ec48) {
        unsigned slot = pas - tls_ec48;
        ++tls_ec9c;
        slot += slot;
        return ItfNewPASAux(tls_ec9c, tls_ec1c[slot + 1].hi, tls_ec1c[slot + 1].lo, tls_ec1c[slot].lo, pas,
                            tls_ec1c[slot].hi);
    }
    return pas;
}

// @ 0x10050e60 exact
unsigned ItfGetRealIndex(unsigned pas)
{
    unsigned start = tls_ec48;
    if (pas < start)
        return pas;
    unsigned slot = pas - start;
    slot += slot;
    return tls_ec1c[slot].lo;
}
