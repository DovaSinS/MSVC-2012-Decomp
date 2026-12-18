// Hash-table updates for the kill vectors of global common-subexpression elimination.

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
extern const unsigned g_100013b4[];
extern const unsigned g_100011b4[];
extern const unsigned g_102e767c[];

struct tagSBV {
    unsigned firstBit;                          // +0
    unsigned low;                               // +4
    unsigned high;                              // +8
    tagSBV *next;                               // +0xc
};

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
    };
    int pool : 8;                               // +4
    unsigned bitCount : 24;
};

struct tagSBVNEXTPOS {
    unsigned char bytes[12];
};

struct tagSYM;

struct HshNode {
    HshNode *field_0;                           // +0, link in owner->field_3c
    HshNode *field_4;                           // +4, link in sym->field_40
    tagSYM *sym;                                // +8
    tagSYM *owner;                              // +0xc
};

struct tagSymInfo28 {
    char pad_0[0x10];
    tagBV *field_10;                            // +0x10
    char pad_14[0x14];
    tagBV *field_28;                            // +0x28
};

struct tagSYM {
    char pad_0[4];
    void *field_4;                              // +4
    unsigned char field_8;                      // +8
    unsigned char field_9;                      // +9
    char pad_a[2];
    void *field_c;                              // +0xc
    void *field_10;                             // +0x10
    char pad_14[8];
    void *field_1c;                             // +0x1c
    unsigned field_20;                          // +0x20
    unsigned field_24;                          // +0x24
    tagSymInfo28 *field_28;                     // +0x28
    char pad_2c[0x10];
    HshNode *field_3c;                          // +0x3c
    HshNode *field_40;                          // +0x40
    char pad_44[4];
    tagBV *field_48;                            // +0x48
};

struct tagSYMBOL;
struct tagPASBVPAIR;

enum tagMEMPOOL { MEMPOOL_8 = 8, MEMPOOL_12 = 12 };
char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned bit);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
tagSBV *__fastcall SbvAddNode(tagBV *bv, tagSBV *node);
void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
unsigned char __fastcall SbvOrWithChange(tagBV *dst, tagBV *src);
void __fastcall HshUpdateKillVectors(tagSYM *sym);
int __fastcall ItfIsTooBigPasIndex(unsigned index);
tagPASBVPAIR *__fastcall ItfAddBvToPasBvPairs(tagPASBVPAIR *list, unsigned pas, tagBV *bv, tagMEMPOOL pool);

struct E29CNode {
    tagSBV *sparse;                             // +0
    signed char index;                          // +4
    char pad_5[3];
};

// The compiler's thread state, offset 8 in the thread block.
struct HshState {
    char pad_0[0x448];
    tagSBV *buckets_448[47];                    // +0x448
    tagSBV *buckets_504[213];                   // +0x504
    tagSBV *buckets_858[1024];                  // +0x858
    char pad_1858[0xe290 - 0x1858];
    void *field_e290;                           // +0xe290
    void *field_e294;                           // +0xe294
    void *field_e298;                           // +0xe298
    E29CNode *current;                          // +0xe29c
    char pad_e2a0[0xeaac - 0xe2a0];
    tagPASBVPAIR *pairs;                        // +0xeaac
    char pad_eab0[4];
    void *field_eab4;                           // +0xeab4
    unsigned field_eab8;                        // +0xeab8
    char pad_ebc[0xebc0 - 0xebc];
    void *field_ebc0;                           // +0xebc0
    void *field_ebc8;                           // +0xebc8
    char pad_ebcc[0xebf4 - 0xebcc];
    tagBV *field_ebf4;                          // +0xebf4
    tagBV *field_ebf8;                          // +0xebf8
    char pad_ebfc[0xec44 - 0xebfc];
    unsigned field_ec44;                        // +0xec44
};

extern __declspec(thread) HshState tls_8;

// Walk a sparse BV chain until the node whose first bit is at least `base`.
static __forceinline tagSBV *HshFindSparseChunk(tagSBV *p, unsigned base)
{
    while (p && p->firstBit < base) {
        tagSBV *q = p->next;
        if (!q)
            return p;
        p = q;
    }
    return p;
}

// Take a node from the free list of bucket `index`, allocating a fresh chunk of
// ten nodes when the bucket is empty, and make it hold one bit of the BV.
static __forceinline tagSBV *HshNewSparseNode(HshState *st, int index, unsigned base,
                                              unsigned bit, tagSBV *old, tagSBV *tail)
{
    tagSBV *node = st->buckets_448[index];
    if (!node) {
        char *chunk = (char *)getmem(0xa0, 8);
        tagSBV *end = (tagSBV *)(chunk + 0x90);
        node = (tagSBV *)(chunk + 0x10);
        st->buckets_448[index] = node;
        tagSBV *p = node;
        while ((char *)p < (char *)end) {
            p->next = (tagSBV *)((char *)p + 0x10);
            p = p->next;
        }
        st->buckets_504[index] = end;
        end->next = 0;
    } else {
        st->buckets_448[index] = node->next;
    }
    node->low = 0;
    node->high = 0;
    node->firstBit = base;
    node->next = old;
    if (tail)
        tail->next = node;
    node->low |= (unsigned)BIT_masks[bit & 0x3f];
    node->high |= g_100013b4[bit & 0x3f];
    return node;
}

// Merge the sparse list `src` into `dst`, taking nodes from the free list when
// `dst` runs out; returns the (possibly grown) destination list.
static __forceinline tagSBV *HshMergeSparse(HshState *st, int index, tagSBV *dst, tagSBV *src)
{
    tagSBV *head = dst;
    tagSBV **tail = &head;
    while (dst && src) {
        if (dst->firstBit < src->firstBit) {
            tail = &dst->next;
            dst = dst->next;
        } else if (dst->firstBit > src->firstBit) {
            tagSBV *node = st->buckets_448[index];
            if (!node) {
                char *chunk = (char *)getmem(0xa0, 8);
                tagSBV *end = (tagSBV *)(chunk + 0x90);
                node = (tagSBV *)(chunk + 0x10);
                st->buckets_448[index] = node;
                tagSBV *p = node;
                while ((char *)p < (char *)end) {
                    p->next = (tagSBV *)((char *)p + 0x10);
                    p = p->next;
                }
                st->buckets_504[index] = end;
                end->next = 0;
            } else {
                st->buckets_448[index] = node->next;
            }
            node->firstBit = src->firstBit;
            node->low = src->low;
            node->high = src->high;
            node->next = dst;
            *tail = node;
            tail = &node->next;
            src = src->next;
        } else {
            dst->low |= src->low;
            dst->high |= src->high;
            tail = &dst->next;
            dst = dst->next;
            src = src->next;
        }
    }
    while (src) {
        tagSBV *node = st->buckets_448[index];
        if (!node) {
            char *chunk = (char *)getmem(0xa0, 8);
            tagSBV *end = (tagSBV *)(chunk + 0x90);
            node = (tagSBV *)(chunk + 0x10);
            st->buckets_448[index] = node;
            tagSBV *p = node;
            while ((char *)p < (char *)end) {
                p->next = (tagSBV *)((char *)p + 0x10);
                p = p->next;
            }
            st->buckets_504[index] = end;
            end->next = 0;
        } else {
            st->buckets_448[index] = node->next;
        }
        node->firstBit = src->firstBit;
        node->low = src->low;
        node->high = src->high;
        node->next = 0;
        *tail = node;
        tail = &node->next;
        src = src->next;
    }
    return head;
}

// Clear one bit in the sparse BV held in *nodes / *words.
static __forceinline void HshClearBit(tagSBV **nodes, unsigned bit, tagBV *bv)
{
    if (!*nodes)
        return;
    unsigned base = (*nodes)->firstBit;
    unsigned off = bit - base;
    unsigned idx = off & 0x3f;
    (*nodes)->low &= (unsigned)BIT_clear_masks[idx];
    (*nodes)->high &= g_100011b4[idx];
}

// @ 0x100d85a0 open other: the original inlines the chunk allocator five times and repeats the sparse-BV merge loop four times with different live ranges; this source factors them into helpers, so the build is about a third of the size.
void HshInsertKill(tagSYM *a, tagSYM *b)
{
    HshNode *n = (HshNode *)getmem(0xc, 0x10);
    n->sym = b;
    n->field_0 = a->field_3c;
    a->field_3c = n;
    n->owner = a;
    n->field_4 = b->field_40;
    b->field_40 = n;

    if (!b->field_48) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0xc);
        bv->pool = 0xc;
        unsigned bits = b->field_20;
        b->field_48 = bv;
        unsigned base = bits & ~0x3f;
        tagSBV *head = HshFindSparseChunk(bv->head, base);
        bv->head = HshNewSparseNode(&tls_8, 12, base, bits, head, 0);
    }

    HshState *st = &tls_8;
    if (a->field_48)
        HshUpdateKillVectors(b);

    if (st->field_eab8 || !st->current)
        return;

    E29CNode *cur = st->current;
    tagSBV *sparse = cur->sparse;
    if (!sparse)
        return;
    int index = cur->index;
    tagSBV *bucket = st->buckets_448[index];
    if (bucket) {
        tagSBV *list = st->buckets_504[index];
        list->next = sparse;
        while (sparse->next)
            sparse = sparse->next;
        st->buckets_504[index] = (tagSBV *)cur->sparse;
        st->buckets_448[index] = 0;
    } else {
        char *chunk = (char *)getmem(0xa0, 8);
        tagSBV *end = (tagSBV *)(chunk + 0x90);
        tagSBV *node = (tagSBV *)(chunk + 0x10);
        st->buckets_448[index] = node;
        tagSBV *p = node;
        while ((char *)p < (char *)end) {
            p->next = (tagSBV *)((char *)p + 0x10);
            p = p->next;
        }
        st->buckets_504[index] = end;
        end->next = 0;
        st->buckets_504[index] = cur->sparse;
        cur->sparse->next = 0;
    }

    tagSBVNEXTPOS pos;
    unsigned reg = SbvNextEx(st->field_ebf4, &pos);
    if (reg == (unsigned)-1)
        reg = SbvNextEx(st->field_ebf8, &pos);
    while (reg != (unsigned)-1) {
        E29CNode *entry = st->current;
        tagSBV **table = (tagSBV **)st->field_e290;
        tagSBV *src = table[reg];
        tagSBV *dst = entry->sparse;
        tagSBV *merged = HshMergeSparse(st, index, dst, src);
        entry->sparse = merged;
        tagSBV *walk = merged;
        while (walk) {
            unsigned lo = walk->low, hi = walk->high;
            if (!(lo | hi)) {
                walk = walk->next;
                continue;
            }
            unsigned bit = 0;
            if (lo) {
                while (!(lo & 1)) { lo >>= 1; ++bit; }
                bit += walk->firstBit;
                walk->low &= (unsigned)BIT_clear_masks[bit & 0x3f];
            } else {
                while (!(hi & 1)) { hi >>= 1; ++bit; }
                bit += walk->firstBit + 0x20;
                walk->high &= g_100011b4[bit & 0x3f];
            }
            walk = walk->next;
        }
        reg = SbvNextEx(0, &pos);
    }
}

void HshUpdateKillVectors(tagSYM *sym);
