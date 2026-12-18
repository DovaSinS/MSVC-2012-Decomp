// Whether a symbol's bit is set in the sparse bit vector of available symbols.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

struct tagSYM {
    char pad_0[0x18];
    void *field_18;                         // 0x18
    void *field_1c;                         // 0x1c
    unsigned field_20;                      // 0x20
};

struct tagSBV {
    unsigned long firstBit;                 // 0
    unsigned low;                           // 4
    unsigned high;                          // 8
    tagSBV *next;                           // 0xc
};
struct tagBV {
    tagSBV *head;                           // 0
};

extern __declspec(thread) tagBV *tls_de08;

// @ 0x10156d20 open regalloc: the original keeps the bit in edi and the aligned bit index in esi and keeps the top-tested node scan; ours uses esi and edx and rotates the scan
unsigned char __fastcall GoptIsSymAvail(tagSYM *sym)
{
    unsigned bit = sym->field_20;
    if (sym->field_18)
        return 0;
    unsigned long first = bit & ~63UL;
    tagBV *bv = tls_de08;
    for (tagSBV *node = bv->head; node; node = node->next) {
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            BitWord mask = BIT_masks[bit & 63];
            if ((node->low & (unsigned)mask) | (node->high & (unsigned)(mask >> 32)))
                return 1;
            return 0;
        }
    }
    return 0;
}
