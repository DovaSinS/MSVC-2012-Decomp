// Global data-flow: build the SDSU (syntactic difference/similarity union) sets.
struct tagBV {
    tagBV *next;                 // +0
    signed char poolId;          // +4
    unsigned char pad[7];        // +5..+0xb
    tagBV *field_c;              // +0xc, free-list link
};

struct SdsuElem {
    unsigned char field_0[8];
    unsigned char kind;          // +8
    unsigned char field_9[0x2f]; // +9..+0x37
    unsigned short field_38;     // +0x38
    unsigned short field_3a;     // +0x3a
    unsigned char field_3c[0x20];// +0x3c..+0x5b
    unsigned field_5c;           // +0x5c
    unsigned field_60;           // +0x60
};

struct SdsuList {
    SdsuList *next;              // +0
    SdsuElem *end;               // +4
    SdsuElem elems[1];           // +0xc
};

struct Tuple {
    unsigned char field_0[0xc];
    unsigned char kind;          // +0xc
    unsigned char flags;         // +0xd
    unsigned char field_e[0xb];  // +0xe..+0x18
    Tuple *next;                 // +0x18
};

struct TupleList {
    Tuple *begin;                // +0x18
    Tuple *end;                  // +0x1c
};

struct tagBLOCK {
    tagBLOCK *next;              // +0
    unsigned char field_4[0x1c]; // +4..+0x1f
    TupleList *tuples;           // +0x20
    unsigned char field_24[0xc]; // +0x24..+0x2f
    tagBV **bv30;                // +0x30
};

struct tagFUNC { unsigned char opaque[1]; };

enum tagMEMPOOL;
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall GdfInstrSdsu(Tuple *t, tagBV *a, tagBV *b);
void __fastcall GdfSDSUInterf(tagFUNC *f);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeNode(tagBV **head, tagBV *node);
void __fastcall SbvAddNode(tagBV **head, tagBV *node);

extern __declspec(thread) unsigned char tls_0[0xdf00];

// @ 0x100db9a0 open layout: this is a split function whose rare GdfInstrSdsu path lives in the cold area; the ordinary build places all blocks together, so the cold piece cannot match
void __fastcall GdfBuildSdsu(tagFUNC *func, tagBLOCK *blk, tagBLOCK *last)
{
    unsigned char *tls = tls_0;

    // Clear the per-tuple state in every list hanging off the global list.
    void *glob = *(void **)(tls + 0x11534);
    SdsuList *list = *(SdsuList **)((unsigned char *)glob + 0x10);
    while ((list = list->next) != 0) {
        for (SdsuElem *e = list->elems; (unsigned char *)e < (unsigned char *)list->end;
             e = (SdsuElem *)((unsigned char *)e + 0x64)) {
            if (e->kind == 0x10)
                continue;
            e->field_5c = 0;
            e->field_60 = 0;
            e->field_3a = (unsigned short)(e->field_3a & 0xfdff);
            e->field_38 = 0;
        }
    }

    // Three work vectors, all from pool 9.
    *(unsigned char *)(tls + 0xdd84) = 0;
    tagBV *bvA = BvAllocPbv((tagMEMPOOL)9);
    bvA->poolId = 9;
    tagBV *bvB = BvAllocPbv((tagMEMPOOL)9);
    bvB->poolId = 9;
    tagBV *bvC = BvAllocPbv((tagMEMPOOL)9);
    bvC->poolId = 9;

    tagBLOCK *stop = blk->next;
    for (tagBLOCK *b = last; b != stop; b = b->next) {
        // Copy the block's bit vector into bvA.
        tagBV *src = *b->bv30;
        tagBV **dst = &bvA->next;
        while (src) {
            if (!*dst) {
                *dst = src;
                break;
            }
            tagBV *node = *dst;
            *dst = node->field_c;
            node->next = src->next;
            node[1] = src[1];
            dst = &node->field_c;
            src = src->field_c;
        }

        // Return bvC's chain to its pool (inlined SbvFreeList).
        tagBV *p = bvC->next;
        if (p) {
            int pool = (signed char)bvC->poolId;
            tagBV **head = (tagBV **)(tls + 0x450 + pool * 4);
            tagBV ***tail = (tagBV ***)(tls + 0x50c + pool * 4);
            if (!*head)
                *head = p;
            else
                (**tail)->field_c = p;
            tagBV *x = p;
            while (x->field_c)
                x = x->field_c;
            **tail = x;
            bvC->next = 0;
        }

        // Visit the tuples of this block.
        for (Tuple *t = b->tuples->begin; t != b->tuples->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            GdfInstrSdsu(t, bvA, bvB);
        }
    }

    GdfSDSUInterf(func);
    SbvFree(bvA);
    SbvFree(bvB);
    SbvFree(bvC);
    *(unsigned *)(tls + 0xdcbc) = 0;
}
