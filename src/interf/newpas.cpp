// interf.obj: allocate a PAS index covering a range of values.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_ebc0;
extern __declspec(thread) unsigned tls_ec48;
extern "C" int g_103f99a4;                              // FWvmSafe, an AccessControlled<int>
struct PasWord { unsigned lo, hi; };
extern __declspec(thread) PasWord *tls_ec1c;

unsigned ItfNewPASAux(unsigned counter, long a, unsigned b, unsigned c, unsigned d, unsigned e);

// @ 0x101724a0 open other: needs the compiler's register choices for the bounds and the cold return block
unsigned __fastcall ItfNewPAS(unsigned pas, long delta, unsigned extra)
{
    if (tls_dcf4 && !g_103f99a4 && tls_ebc0 && pas >= tls_ec48) {
        unsigned slot = (pas - tls_ec48) * 2;
        return ItfNewPASAux(tls_ec1c[slot].hi, delta + tls_ec1c[slot + 1].hi,
                            extra, tls_ec1c[slot].lo, pas, 0);
    }
    return pas;
}
