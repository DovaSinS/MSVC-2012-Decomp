// Giving every local symbol in the scope list its interference number.
#include "internal.h"

extern __declspec(thread) int tls_index;

struct SymEntry {                       // 0x64 bytes
    char pad_0[8];
    unsigned char kind_8;
    unsigned char flags_9;
    unsigned char byte_a;
    char pad_b[0x31];
    int field_3c;
    char pad_40[0x24];
};
struct SymListNode {
    SymListNode *next;
    char *end;                          // one past the last symbol
    char pad_8[4];
    SymEntry syms[1];                   // at 0xc
};
struct ScopeHead {
    char pad_0[0x10];
    SymListNode *head;                  // at 0x10
};
extern __declspec(thread) ScopeHead *tls_11534;

void __fastcall ItfSetSymNum(tagSYM *, unsigned);
void __fastcall SbvSetBit(tagBV *, unsigned long);

// @ 0x101ac4a0 open layout: the instruction set matches; the original keeps the bounds check at the top of the symbol loop (no rotated do-while with a leading jmp), branches on the flag with jne to the shared bit-set block, and leaves mov edx,num after the test; every source shape tried (switch, if chain in either order, while/for/do-while) keeps the rotation and the inverted branches
unsigned __fastcall EnumerateLocalSyms(tagBV *bv1, tagBV *bv2)
{
    SymListNode *node = tls_11534->head;
    unsigned num = 1;
    while (node) {
        for (SymEntry *s = node->syms; (char *)s < node->end; s = (SymEntry *)((char *)s + 0x64)) {
            unsigned char k = s->kind_8;
            if (k == 0x10) {
                ;                       // already numbered
            } else if (k == 4) {
                if (s->flags_9 & 2)
                    SbvSetBit(bv1, (unsigned long)num);
                else
                    ItfSetSymNum((tagSYM *)s, num++);
            } else if (k == 5) {
                if (s->flags_9 & 2)
                    SbvSetBit(bv1, (unsigned long)num);
                else
                    s->byte_a |= 4;
                SbvSetBit(bv2, (unsigned long)num);
                ItfSetSymNum((tagSYM *)s, num++);
            } else {
                s->field_3c = 0;
            }
        }
        node = node->next;
    }
    return num;
}
