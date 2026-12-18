// Global data-flow: walk the blocks and update the available-expression sets.
struct tagBV {
    tagBV *next;                 // +0
    signed char poolId;          // +4
    unsigned char pad[7];        // +5..+0xb
    tagBV *field_c;              // +0xc
};

struct PoolRec {
    unsigned char pad[0xc];
    tagBV *last;                 // +0xc
};

struct Tuple {
    void *vtable;                // +0
    Tuple *next;                 // +4
    unsigned char pad[5];        // +8..+0xc
    unsigned char flags;         // +0xd
    unsigned char rest[0x32];
};

struct tagBLOCK {
    tagBLOCK *next;              // +0
    unsigned char pad_4[0x18];   // +4..+0x1b
    Tuple *header;               // +0x1c
    Tuple *first;                // +0x20
    unsigned char pad_24[0x20];  // +0x24..+0x43
    tagBV *bv44;                 // +0x44
    tagBV *bv48;                 // +0x48
    tagBV *bv4c;                 // +0x4c
};

void __fastcall GdfUpdateGenKillForAvail(Tuple *t);
void __fastcall GdfCalcAvail(tagBLOCK *a, tagBLOCK *b);

extern __declspec(thread) unsigned char tls_0[0xdf00];

// Inlined SbvFreeList: return a bit-vector's chain to its memory pool.
static __forceinline void FreeBvList(tagBV *bv)
{
    tagBV *p = bv->next;
    if (!p)
        return;
    int pool = (signed char)bv->poolId;
    tagBV **head = (tagBV **)(tls_0 + 0x450 + pool * 4);
    PoolRec **tail = (PoolRec **)(tls_0 + 0x50c + pool * 4);
    if (!*head)
        *head = p;
    else
        (*tail)->last = p;
    while (p) {
        tagBV *q = p->field_c;
        if (!q)
            break;
        p = q;
    }
    *tail = (PoolRec *)p;
    bv->next = 0;
}

// @ 0x10057fc0 open regalloc: in the three inlined SbvFreeList copies the chain head lands in ecx and the pool id in edx; the original swaps those (head in edx, pool in ecx) and saves esi/edi in the prologue instead of at first use
void __fastcall GdfAvailableExpressions(tagBLOCK *a, tagBLOCK *b)
{
    tagBLOCK *end = b->next;
    for (tagBLOCK *blk = a; blk != end; blk = blk->next) {
        *(tagBV **)(tls_0 + 0xdd64) = blk->bv44;
        *(tagBV **)(tls_0 + 0xdd68) = blk->bv48;
        *(tagBV **)(tls_0 + 0xdd6c) = blk->bv4c;
        FreeBvList(*(tagBV **)(tls_0 + 0xdd64));
        FreeBvList(*(tagBV **)(tls_0 + 0xdd68));
        FreeBvList(*(tagBV **)(tls_0 + 0xdd6c));
        Tuple *t = blk->header->next;
        while (t != blk->first) {
            if (t->flags & 1)
                GdfUpdateGenKillForAvail(t);
            t = t->next;
        }
        tagBV *zero = 0;
        *(tagBV **)(tls_0 + 0xdd64) = zero;
        *(tagBV **)(tls_0 + 0xdd68) = zero;
        *(tagBV **)(tls_0 + 0xdd6c) = zero;
    }
    GdfCalcAvail(a, b);
}
