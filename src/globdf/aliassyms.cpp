// Global data-flow: mark the symbols aliased by a tuple as live.
struct tagBV {
    unsigned word;               // +0, the word index of the first bit
    unsigned char pad[8];        // +4..+0xb
    tagBV *next;                 // +0xc, next word in the vector
    unsigned lo;                 // +0x10? bit words follow
};

struct AliasNode {
    AliasNode *next;             // +0
    unsigned char kindNode;      // +4
    unsigned char field_5[3];
    unsigned char kind;          // +8
    unsigned char field_9[3];
    void *field_c;               // +0xc
    void *field_18;              // +0x18
    unsigned pos;                // +0x20, the bit position
    void *field_24;
    void *field_38;              // +0x38, the next alias node
};

struct AliasGroup {
    void *field_0;
    AliasNode *node;             // +4
};

struct SymInfo {
    unsigned flags;              // +0x20
};

extern unsigned BIT_masks[];
extern unsigned BIT_clear_masks[];
extern unsigned g_100013b4[];
extern unsigned g_100011b4[];

tagBV *__fastcall SbvAlloc(tagBV *like);
void __fastcall SbvFreeNode(tagBV **head, tagBV *node);

extern __declspec(thread) unsigned char tls_0[0xdf00];

static __forceinline void SetBit(tagBV *bv, unsigned pos)
{
    unsigned word = pos & ~0x3f;
    unsigned bit = pos & 0x3f;
    tagBV *p = bv;
    while (p && *(unsigned *)p != word)
        p = *(tagBV **)((unsigned char *)p + 0xc);
    if (!p)
        return;
    *(unsigned *)((unsigned char *)p + 4) |= BIT_masks[bit * 2];
    *(unsigned *)((unsigned char *)p + 8) |= g_100013b4[bit * 2];
}

static __forceinline void ClearBit(tagBV *bv, unsigned pos)
{
    unsigned word = pos & ~0x3f;
    unsigned bit = pos & 0x3f;
    tagBV *p = bv;
    while (p && *(unsigned *)p != word)
        p = *(tagBV **)((unsigned char *)p + 0xc);
    if (!p)
        return;
    *(unsigned *)((unsigned char *)p + 4) &= BIT_clear_masks[bit * 2];
    *(unsigned *)((unsigned char *)p + 8) &= g_100011b4[bit * 2];
}

// @ 0x1016e980 open regalloc: the bit-vector word walk and the SbvAlloc insertion are register-allocated differently from the original, and the profile moves the rare allocation path out of line
void __fastcall GdfSetAliasSymsLive(unsigned index, tagBV *live, tagBV *kill)
{
    unsigned char *tls = tls_0;
    if (index >= *(unsigned *)(tls + 0xec48))
        return;

    void **table = *(void ***)(tls + 0xebf0);
    AliasGroup *group = (AliasGroup *)table[index];
    AliasNode *tail = 0;
    if (!group)
        return;

    AliasNode *node = group->node;
    while (node) {
        if (node->kind != 0xc) {
            SymInfo *info = *(SymInfo **)((unsigned char *)node + 0xc);
            SymInfo *base = *(SymInfo **)((unsigned char *)info + 0xc);
            if (*(unsigned *)((unsigned char *)base + 4) &&
                *(void **)((unsigned char *)info + 4) &&
                !((*(unsigned *)((unsigned char *)info + 4 + 0x20)) & 0x400)) {

                if (!*(void **)((unsigned char *)node + 0x18)) {
                    SetBit(live, node->pos);
                    ClearBit(kill, node->pos);
                } else {
                    unsigned bit = node->pos & 0x3f;
                    unsigned word = node->pos & ~0x3f;
                    tagBV **link = &live;
                    while (*link && (*(unsigned *)*link) < word)
                        link = (tagBV **)((unsigned char *)*link + 0xc);
                    if (!*link || (*(unsigned *)*link) != word) {
                        tagBV *fresh = SbvAlloc(live);
                        *(unsigned *)fresh = word;
                        *(tagBV **)((unsigned char *)fresh + 0xc) = *link;
                        *link = fresh;
                    }
                    (*(unsigned **)((unsigned char *)*link + 4))[0] |= BIT_masks[bit * 2];
                    (*(unsigned **)((unsigned char *)*link + 8))[0] |= g_100013b4[bit * 2];
                }
            }
        } else {
            unsigned char c = *(unsigned char *)((unsigned char *)node + 0x38);
            (void)c;
        }
        AliasNode *next = *(AliasNode **)((unsigned char *)node);
        if (!next && tail) {
            next = tail;
            tail = 0;
        }
        node = next;
    }
}
