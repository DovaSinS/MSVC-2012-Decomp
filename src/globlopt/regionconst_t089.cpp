// Whether a tuple's symbol is known to be constant in the current region.
#include "tuple.h"

typedef unsigned long BitWord;
extern const BitWord BIT_masks[];
extern const BitWord g_100013b4[];

struct tagSBV {
    unsigned long firstBit;             // +0
    unsigned low;                       // +4
    unsigned high;                      // +8
    tagSBV *next;                       // +0xc
};
struct tagBV { tagSBV *head; };
extern __declspec(thread) tagBV *tls_de14;
extern __declspec(thread) tagBV *tls_de28;
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

#pragma pack(push, 1)
struct LoptSym {
    char pad_0[0x8];
    unsigned char kind;                 // +8
    char pad_9[0x18 - 9];
    int field_18;                       // +0x18
    char pad_1c[0x20 - 0x1c];
    unsigned long field_20;             // +0x20
    char pad_24[0x3a - 0x24];
    unsigned short field_3a;            // +0x3a
};
#pragma pack(pop)

// @ 0x10111530 open regalloc: the original keeps the kind mask in edx, the sym in edx and the sparse-bit-vector node in ecx, with no ebx save; this build needs a seventh live value and spills tls_index into ebx
unsigned char __fastcall LoptIsRegionConstant(Tuple *t)
{
    unsigned long kindBit = 1UL << t->kind;
    if ((kindBit & 0x180) || (kindBit & 0x18))
        return 1;
    if (t->kind != 2)
        return 0;

    LoptSym *sym = (LoptSym *)t->sym;
    tagSBV *node = 0;
    if (!(sym->field_3a & t->kind)) {
        if (sym->field_18)
            return 0;
        unsigned long first = sym->field_20 & ~63UL;
        for (node = tls_de14->head; node; node = node->next)
            if (node->firstBit >= first)
                break;
        if (node && node->firstBit != first)
            node = 0;
    }
    if (node) {
        unsigned idx = 2 * (sym->field_20 & 63);
        if ((BIT_masks[idx] & node->low) | (g_100013b4[idx] & node->high))
            return 0;
    }
    if (sym->kind != 3)
        return 0;
    if (!SbvTestBit(tls_de28, sym->field_20))
        return 0;
    return 1;
}
