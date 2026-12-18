// Checking that an induction variable is safe to use in an optimization.
#include "tuple.h"

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 g_100013b4[];

struct tagBV;
struct IVSafeSym {
    char field_0[0x20];
    unsigned bit;
};
struct KeyNode {
    int key;
    char pad[4];
    unsigned __int64 bits1;
    unsigned __int64 bits2;
    KeyNode *next;
};
struct SchedState {
    char pad[0xdd8c];
    KeyNode *head;
    char pad2[0x8c];
    tagBV *safeSet;
};
extern __declspec(thread) SchedState tls_8;
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x1010ffa0 open regalloc: the original computes the key in edx, the node in ecx and the mask words in esi/eax; the build keeps the symbol in edi and rotates the loop.
unsigned char __fastcall LoptIsInductionVariableSafe(Tuple *t)
{
    if (!((1u << t->kind) & 6))
        return 0;
    IVSafeSym *sym = (IVSafeSym *)t->sym;
    unsigned bit = sym->bit;
    KeyNode *node = tls_8.head;
    if (node) {
        int key = bit & ~0x3f;
        while (node->key < key)
            node = node->next;
        if (node->key != key)
            return 0;
        unsigned idx = bit & 0x3f;
        if (!((BIT_masks[idx] & node->bits1) | (g_100013b4[idx] & node->bits2)))
            return 0;
    }
    if (t->field_2c == 0)
        return 0;
    return SbvTestBit(tls_8.safeSet, bit) != 0;
}
