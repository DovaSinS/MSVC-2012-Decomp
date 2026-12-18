#include "lur.h"

struct tagFUNC { char pad[0xc]; int field_c; };
struct C2State { char pad[0x394]; int flags; };

extern __declspec(thread) C2State *tls_850;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) volatile int tls_ef7c;
extern __declspec(thread) volatile int tls_ef80;
extern __declspec(thread) volatile int tls_ef84;
extern __declspec(thread) volatile int tls_ef88;
extern __declspec(thread) volatile int tls_ef8c;
extern __declspec(thread) volatile int tls_ef90;
extern __declspec(thread) volatile int tls_ef94;
extern __declspec(thread) volatile int tls_ef98;
extern __declspec(thread) volatile int tls_efa0;
extern __declspec(thread) volatile int tls_efa4;
extern __declspec(thread) volatile int tls_efa8;
extern __declspec(thread) volatile int tls_efac;
extern __declspec(thread) volatile int tls_efb0;
extern __declspec(thread) volatile int tls_efb4;

// @ 0x1009b6f0 open layout: instructions and TLS stores match; the build saves esi in the prologue and falls through
// to the large store block, while the original saves esi after the second test and jumps to that block.
int __fastcall LurWorthIt(tagFUNC *func)
{
    int one = 1;
    int zero = 0;
    if ((tls_850->flags & 0x40000000) == 0 && tls_1073c != one && func->field_c != zero) {
    tls_ef7c = zero;
    tls_ef80 = zero;
    tls_ef84 = zero;
    tls_ef88 = zero;
    tls_efa4 = one;
    tls_efac = one;
    tls_ef98 = one;
    tls_ef90 = zero;
    tls_efa0 = zero;
    tls_ef94 = zero;
    tls_efb0 = one;
    tls_efa8 = one;
    tls_ef8c = zero;
    tls_efb4 = one;
    return one;
    }
    return 0;
}
