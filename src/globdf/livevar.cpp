// Global data-flow: a forward walk over the blocks of a region, rebuilding
// the four per-block live/dead bit vectors from the tuples in each block.
// Reconstructed from the disassembly of 17.00.61030 (globdf.obj).
#include "gdf.h"

#pragma pack(push, 1)
struct tagBLOCK {
    unsigned field_0;
    void *field_4;            // the block after this one in the region walk
    void *field_8;
    void *field_c;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1c;           // the tuple at which the walk through this block stops
    Tuple *first;             // +0x20
    tagBV *bv_24;
    tagBV *bv_28;
    tagBV *bv_2c;
    tagBV *bv_30;
    tagBV *bv_34;
    tagBV *bv_38;
    tagBV *bv_3c;
    tagBV *bv_40;
};

struct tagSYM {
    void *field_0;
    tagSYM *next;             // +4
    void *field_8;
    unsigned char opcode;     // +0xc
    unsigned char flags;      // +0xd
    unsigned char field_e[0xb];
    void *field_18;
    void *field_1c;
    unsigned bitIndex;        // +0x20
    void *sym_24;             // +0x24
    unsigned char field_28[8];
    void *sym_30;             // +0x30
    void *sym_34;             // +0x34
    unsigned short flags_3a;  // +0x3a
};
#pragma pack(pop)

// The compiler's global state lives in thread-local storage.  The offsets
// below are the fields of that block used by this walk.
extern __declspec(thread) unsigned char tls_0[0x12400];
#define tls_liveIn   (*(tagBV **)(&tls_0[0xdd54]))
#define tls_field58  (*(tagBV **)(&tls_0[0xdd58]))
#define tls_field5c  (*(tagBV **)(&tls_0[0xdd5c]))
#define tls_field60  (*(tagBV **)(&tls_0[0xdd60]))
#define tls_field74  (*(tagBV **)(&tls_0[0xdd74]))
#define tls_de62     (tls_0[0xde62])
#define tls_de65     (tls_0[0xde65])
#define tls_123f4    (*(unsigned *)(&tls_0[0x123f4]))
#define tls_slot(i)  (*(tagBV **)(&tls_0[0x450 + (int)(i) * 4]))
#define tls_slot2(i) (*(tagBV **)(&tls_0[0x50c + (int)(i) * 4]))

extern const unsigned long BIT_masks[];
extern const unsigned long BIT_clear_masks[];
extern const unsigned long g_100013b4[];
extern const unsigned long g_100011b4[];

// @ 0x100d6bc0 open other: 828-byte build against the original's 1423 in the hot piece; the original inlines its bit-vector walking, reserves sub esp,0x34 with thirteen stack slots and keeps the region base in ebx, so every register and scheduling choice differs.
void GdfLiveVariableAnalysis(tagBLOCK *a, tagBLOCK *b)
{
    tagBLOCK *end = (tagBLOCK *)a->field_4;
    if (b == end) {
        GdfCalcLiveDead(a, b);
        return;
    }

    for (tagBLOCK *block = b; block != end; block = (tagBLOCK *)block->field_4) {
        tls_liveIn  = block->bv_24;
        tls_field58 = block->bv_28;
        tls_field5c = block->bv_34;
        tls_field60 = block->bv_38;
        SbvFreeList(tls_liveIn);
        SbvFreeList(tls_field58);
        SbvFreeList(tls_field5c);
        SbvFreeList(tls_field60);
        SbvFreeList(block->bv_2c);
        SbvFreeList(block->bv_30);
        SbvFreeList(block->bv_3c);
        SbvFreeList(block->bv_40);

        if (!block->field_0)
            continue;

        Tuple *t = block->first ? block->first->prev : 0;
        Tuple *stop = (Tuple *)block->field_1c;
        while (t != stop) {
            int nextTuple = 0;

            if ((t->flags & 1) && t->opcode != 0x529) {
                unsigned char special = ((unsigned char *)&t->field_24)[1];

                if (tls_de62) {
                    // rare profile block: opcode 4 is just skipped, anything
                    // else goes through the common path below.
                    if (special == 4)
                        nextTuple = 1;
                }
                if (!nextTuple && special != 1 && special != 2) {
                    if (special == 0x12) {
                        // WvmIsMBSpecialOverlap path.
                        tagSYM *s = (tagSYM *)t->dst;
                        if (s && WvmIsMBSpecialOverlap((tagSYM *)t->src, s)) {
                            SbvSetBit(tls_liveIn, (unsigned long)s->bitIndex);
                            SbvClrBit(tls_field58, (unsigned long)s->bitIndex);
                        }
                    } else {
                        // first symbol list: kill symbols whose def is dead.
                        tagSYM *s = (tagSYM *)t->dst;
                        while (s) {
                            unsigned op = (unsigned)s->opcode - 1;
                            if (op <= 1 && (((1u << s->opcode) & 6) != 0)) {
                                void *def = s->sym_24;
                                if (!def || !*((unsigned char *)def + 0x18)) {
                                    GdfKillSym(s);
                                    s = s->next;
                                    continue;
                                }
                            }
                            // switch on the opcode: update one of the four
                            // bit vectors, adding or clearing a bit.
                            unsigned char kind = s->opcode;
                            switch (kind) {
                            case 0:
                            case 1:
                                if (((1u << kind) & 6) != 0) {
                                    tagSBV *node = SbvGetOrAddNode(tls_liveIn, s->bitIndex);
                                    unsigned ix = s->bitIndex & 0x3f;
                                    *(unsigned *)((char *)node + 4) |= BIT_masks[ix];
                                    *(unsigned *)((char *)node + 8) |= g_100013b4[ix];
                                }
                                break;
                            case 2: {
                                int idx = *(signed char *)((char *)tls_0 + 4);
                                tagBV *src = tls_slot(idx);
                                if (src) {
                                    tagSBV *from = SbvAlloc(src);
                                    tls_slot(idx) = (tagBV *)from;
                                    tls_slot2(idx) = (tagBV *)((char *)from + 0x90);
                                }
                                SbvCopy(tls_liveIn, tls_field74);
                                break;
                            }
                            case 3: {
                                int idx = *(signed char *)((char *)tls_0 + 4);
                                tagBV *src = tls_slot(idx);
                                if (src) {
                                    tagSBV *from = SbvAlloc(src);
                                    tls_slot(idx) = (tagBV *)from;
                                    tls_slot2(idx) = (tagBV *)((char *)from + 0x90);
                                }
                                SbvCopy(tls_field58, tls_field74);
                                break;
                            }
                            case 4:
                                GdfGenAliases(0);
                                break;
                            case 5:
                                SbvFreeNode(tls_liveIn);
                                break;
                            case 6:
                                SbvFreeNode(tls_field58);
                                break;
                            default:
                                break;
                            }

                            // second symbol list: test and update live/dead.
                            tagSYM *u = (tagSYM *)t->src;
                            while (u) {
                                if (!GdfShouldIgnoreSymInAliveVarAnalysis(u)) {
                                    unsigned long bit = u->bitIndex;
                                    unsigned long base = bit & ~0x3fu;
                                    tagSBV *node = SbvGetOrAddNode(tls_liveIn, bit);
                                    unsigned long shift = bit & 0x3f;
                                    *(unsigned *)((char *)node + 4) |= BIT_masks[shift];
                                    *(unsigned *)((char *)node + 8) |= g_100013b4[shift];
                                    tagSBV *other = SbvAlloc(tls_field58);
                                    *(unsigned *)((char *)other + 4) &= BIT_clear_masks[shift];
                                    *(unsigned *)((char *)other + 8) &= g_100011b4[shift];
                                }
                                u = u->next;
                            }
                            s = s->next;
                        }
                    }
                }
            }

            (void)nextTuple;
            t = t->next;
        }
        SbvAnd(tls_field5c, tls_field74);
    }
    GdfCalcLiveDead(a, b);
}
