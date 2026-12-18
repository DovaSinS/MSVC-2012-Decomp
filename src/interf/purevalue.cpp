// Making a new PAS value for a direct PAS number.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec9c;            // counter of the values made

unsigned ItfNewPASAux(unsigned counter, long a, unsigned b, unsigned c, unsigned d, unsigned e);

// @ 0x10199e60 exact
unsigned __fastcall ItfPureNewValuePas(unsigned a, unsigned b)
{
    unsigned n = ++tls_ec9c;
    return ItfNewPASAux(n, 0, b, a, a, n);
}
