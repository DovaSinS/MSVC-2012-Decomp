// Marking the symbols a tuple's assembly refers to in the per-PAS bit vectors.
#include "fleet/tuple_s045.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) tagBV **tls_ebf4;
extern __declspec(thread) tagBV **tls_ebfc;

unsigned __fastcall SSGetPASIndex(tagSYMBOL *sym);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// One link of the reference lists hanging off a tuple.
struct AsmRef {
    AsmRef *next;                       // +0
    int field_4;
    int field_8;
    unsigned char kind;                 // +0xc
    char pad_d[0x17];
    void *field_24;                     // +0x24
};

struct RefNode {
    char pad_0[8];
    unsigned char byte_8;               // +8
    unsigned char byte_9;               // +9
    char pad_a[2];
    tagSYMBOL *sym;                     // +4 from this node's base in the original
};

struct SymRef {
    char pad_0[0x34];
    unsigned char byte_34;
};

// @ 0x101cce10 open other: the two reference chains and the tuple walk are present, but the allocator keeps tls_index in ebx and spills the tuple where the original keeps the tuple in esi and reloads tls_index
void __fastcall ProcessAsmReferencedBySym(Tuple *t)
{
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        unsigned idx = tls_index;
        // The first reference list.
        AsmRef *r = (AsmRef *)t->src;
        for (; r; r = r->next) {
            if (((1u << r->kind) & 0xe) == 0)
                continue;
            RefNode *q = *(RefNode **)((char *)r->field_24 + 0xc);
            if (q->byte_8 == 7 || q->byte_8 == 8)
                continue;
            if (!(q->byte_9 & 2))
                continue;
            tagSYMBOL *sym = *(tagSYMBOL **)((char *)q + 4);
            if (((SymRef *)sym)->byte_34 != 1)
                continue;
            unsigned pas = SSGetPASIndex(sym);
            SbvSetBit(tls_ebf4[pas], pas);
        }
        // The second reference list.
        r = (AsmRef *)t->dst;
        for (; r; r = r->next) {
            if (((1u << r->kind) & 0xe) == 0)
                continue;
            RefNode *q = *(RefNode **)((char *)r->field_24 + 0xc);
            if (q->byte_8 == 7 || q->byte_8 == 8)
                continue;
            if (!(q->byte_9 & 2))
                continue;
            tagSYMBOL *sym = *(tagSYMBOL **)((char *)q + 4);
            if (((SymRef *)sym)->byte_34 != 1)
                continue;
            unsigned pas = SSGetPASIndex(sym);
            SbvSetBit(tls_ebfc[pas], pas);
        }
        (void)idx;
    }
}
