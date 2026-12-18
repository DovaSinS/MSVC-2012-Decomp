// Add a physical register back into the per-width available-register bit vectors. Each register slot owns a 64-register
// block in the sorted list inside the matching bit vector; the two masks carry the availability and preference bits.
struct tagSBVNode { unsigned key; unsigned bits4; unsigned bits8; tagSBVNode *next; };
struct tagBV { tagSBVNode *head; unsigned char pool_kind; unsigned char pad[3]; };
struct RegSlot {
    char pad0[0x10];
    RegSlot *next;
    char pad1[0xc];
    unsigned regnum;
    unsigned width;
    char pad2[0x3c];
};
extern __declspec(thread) RegSlot *tls_113f4;
extern __declspec(thread) tagBV *tls_11970, *tls_11974, *tls_11978, *tls_1197c;
extern const unsigned long long BIT_masks[64];
extern const unsigned long long g_100013b4[64];
tagSBVNode *__fastcall SbvAlloc(tagBV *bv);

// @ 0x100928c0 open regalloc: the compiler keeps the slot in ebx and spills the register number, while the original keeps the slot in esi and the register number in ebx. It also places the node-search cold blocks differently.
void __fastcall NColMdSetAvailReg(unsigned long reg) {
    RegSlot *slot = tls_113f4 + reg;
    tagBV *bv;
    tagSBVNode **link;
    tagSBVNode *node;
    unsigned long rnum, base;
    while (slot) {
        rnum = slot->regnum;
        base = rnum & 0xffffffc0;
        switch (slot->width) {
        case 8: bv = tls_11978; break;
        case 0x10: bv = tls_11974; break;
        case 0x20: bv = tls_1197c; break;
        default: bv = tls_11970; break;
        }
        link = &bv->head;
        node = *link;
        if (!node) {
            node = SbvAlloc(bv);
            node->key = base;
            node->next = *link;
            *link = node;
        } else if (node->key < base) {
            do {
                link = &node->next;
                node = *link;
            } while (node && node->key < base);
            if (!node || node->key != base) {
                node = SbvAlloc(bv);
                node->key = base;
                node->next = *link;
                *link = node;
            }
        } else if (node->key != base) {
            node = SbvAlloc(bv);
            node->key = base;
            node->next = *link;
            *link = node;
        }
        node->bits4 |= (unsigned)BIT_masks[rnum & 0x3f];
        node->bits8 |= (unsigned)g_100013b4[rnum & 0x3f];
        slot = slot->next;
    }
}
