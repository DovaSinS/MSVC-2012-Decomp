// Whether a PAS set contains nothing but stack-symbol references.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_dcf4;
extern int FWvmSafe;
extern __declspec(thread) void *tls_ebc0;
extern __declspec(thread) unsigned tls_ec48;
extern __declspec(thread) char *tls_ec1c;
extern __declspec(thread) void **tls_ebf0;
extern __declspec(thread) tagBV *tls_ecfc;
extern __declspec(thread) tagSYM *tls_ec30;
extern __declspec(thread) tagSYM *tls_ec34;

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

struct SymNode {
    SymNode *field_0;
    tagSYM *field_4;
};

// @ 0x1019abf0 open schedule: the original loads the TLS array base (mov edx,[tls_index]/mov eax,fs:[2c]/mov esi,[eax+edx*4]) at the very top before the `pas == 1` test; here it is sunk below that early-exit branch. The tail is also a merge-free switch (sete al / shared epilogue) versus this build's chain of compares, another layout choice driven by the profile. The field tests and SbvTestBit call are otherwise the same.
int __fastcall ItfIsOnlyStackSymPas(unsigned pas)
{
    if (pas == 1 || !tls_dcf4 || FWvmSafe || !tls_ebc0)
        return 0;
    if (pas < tls_ec48)
        return 0;
    unsigned off = pas - tls_ec48;
    unsigned index = *(unsigned *)(tls_ec1c + 16 * off);
    SymNode *node = (SymNode *)tls_ebf0[index];
    if (!node)
        return 0;
    if (SbvTestBit(tls_ecfc, index))
        return 0;
    while (node) {
        tagSYM *sym = node->field_4;
        unsigned char kind = sym->byte_8;
        if (kind == 0xc) {
            if (sym == tls_ec30 || sym == tls_ec34)
                return 0;
            return 1;
        }
        if (kind == 5) {
            node = node->field_0;
            continue;
        }
        if (kind == 4)
            return 1;
        return 0;
    }
    return 1;
}
