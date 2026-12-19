// Choosing which value gives up its register over a stretch of code where another value needs one.

#include <string.h>
#pragma intrinsic(memset)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL { MP_8 = 8 };

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord bits;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;                               // 0x4
};

struct tagSYM;
class Tuple {
public:
    char pad_0[0xd];
    unsigned char flags;                            // 0xd
    static Tuple *FindSrcRegInterf(Tuple *, tagSYM *);
};
enum { TUPLE_IS_INSTR = 1 };

// A physical register. Registers that share bits hang on one chain from the widest of them.
struct tagSYM {
    unsigned type;                                  // the low 12 bits: its size
    char pad_4[8];
    tagSYM *widest;                                 // 0xc
    tagSYM *nextAlias;                              // 0x10
    char pad_14[0xc];
    unsigned index;                                 // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[0x38];
    unsigned short Size() const { return (unsigned short)type & 0xfff; }
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLLOAD {
    int field_0[5];
    unsigned position;                              // 0x14
    int field_18[2];
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    tagSYM *reg;                                    // 0x1c
    char pad_20[0xc];
    unsigned first;                                 // 0x2c, the stretch over which the register is held
    unsigned last;                                  // 0x30
};
struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;                         // 0x8
    char pad_c[8];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    tagNCOLTUPNUMLIST *appears;                     // 0x1c, definitions and uses in order
    tagBV *stored;                                  // 0x20, the definitions that are stored to memory already
    char pad_24[0x28];
    unsigned flags;                                 // 0x4c
    char pad_50[0xc];
};
enum { LIFE_FOLDED = 1, LIFE_NO_FOLD = 8, LIFE_DONE = 0x100 };

struct tagLOOP;
struct tagHOTZONE;
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0xa8];
    tagLOOP *loop;                                  // 0xac
    char pad_b0[4];
    tagHOTZONE *zone;                               // 0xb4
    unsigned number;                                // 0xb8
};
struct tagLOOP {
    char pad_0[0x18];
    tagBLOCK *lastBlock;                            // 0x18
    char pad_1c[0x30];
    unsigned char flags;                            // 0x4c
};
struct tagHOTZONE {
    char pad_0[0xc];
    tagBLOCK *first;                                // 0xc
    tagBLOCK *last;                                 // 0x10
};
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;                         // 0x24
    char pad_28[0xc];
};

// Part of the thread's block that the code addresses from its start at offset 8.
struct AllocatorState {
    char pad_0[0x113ec];
    tagSYM *physRegs;                               // 0x113f4 of the thread's block
};
extern __declspec(thread) AllocatorState tls_8;
extern __declspec(thread) tagNCOLLIFETIME *tls_f640;
extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) tagBLOCK **tls_f64c;
extern __declspec(thread) unsigned *tls_f650;       // the number of the block a tuple is in
extern __declspec(thread) Tuple **tls_f654;         // the tuple at a position
extern __declspec(thread) unsigned *tls_f674;       // the depth at a position
extern __declspec(thread) unsigned tls_f6b8;        // the number of lifetimes

tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFree(tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
int NColZoneIsProblematic(tagHOTZONE *);
tagSYM *NColDesiredReg(tagSYM *, unsigned, tagBV *);
int NColPointReachesPoint(unsigned, unsigned);
int NColBlPostDominatesBl(unsigned, unsigned);
int LgIsParentLoop(tagLOOP *, tagLOOP *);
int NColEasyRecalc(unsigned);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColShouldRecalc(unsigned, tagSYM *);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

static __forceinline tagBV *SbvCreateInline(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63;
    tagSBV **link = (tagSBV **)&bv->head;
    tagSBV *node;
    for (node = *link; node; node = *link) {
        if (node->firstBit >= base)
            break;
        link = &node->next;
    }
    if (!node || node->firstBit != base) {
        node = SbvAlloc(bv);
        node->firstBit = base;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}
static __forceinline tagSBV *FindChunk(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63;
    for (tagSBV *node = bv->head; node; node = node->next) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return node;
            return 0;
        }
    }
    return 0;
}
static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = FindChunk(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}
static __forceinline int Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}
static __forceinline tagNCOLTUPNUMLIST *FirstInWindow(tagNCOLTUPNUMLIST *list, unsigned first, unsigned last)
{
    for (; list; list = list->next)
        if (list->position <= last && list->position >= first)
            return list;
    return 0;
}

// Which region is taken: one whose gap spans the window's whole hot zone before one that does not; then the cheapest,
// where the cost is the sum of 1 << depth over the owner's definitions that reach the window, are not stored yet and are
// not followed by a later definition that always runs (-1 when the value is easy to make again, 0 when its load can be
// replaced); then the longest gap. The first one found stays on a full tie.
// @ 0x10071950 open 88% regalloc: the whole body; left are the registers (the original keeps reg in ebx and life in edi over the tests), the walk over the window's tuples through a pointer, and the block order of the profile
tagNCOLREGION *NColSearchForRegionWithGap(unsigned first, unsigned last, unsigned size, tagBV *useable,
                                          tagNCOLLIFETIME **owner, unsigned *gapFirst, unsigned *gapLast, tagSYM *sym)
{
    tagNCOLLOAD load;
    memset(&load, 0, sizeof(load));
    tagBV *regs = SbvCreateInline(MP_8);            // the usable registers and all that share bits with them
    tagSBVNEXTPOS pos;
    for (unsigned long r = SbvNextEx(useable, &pos); r != (unsigned long)-1; r = SbvNextEx(0, &pos)) {
        tagSYM *reg = &tls_8.physRegs[r];
        for (tagSYM *alias = reg->widest; alias; alias = alias->nextAlias)
            if (Overlap(alias, reg))
                SetBit(regs, alias->index);
    }

    tagHOTZONE *zone = tls_f64c[tls_f650[first]]->zone;
    unsigned zoneFirst, zoneLast;
    if (zone && !NColZoneIsProblematic(zone)) {
        zoneFirst = tls_f648[zone->first->number].firstPosition;
        zoneLast = tls_f648[zone->last->number + 1].firstPosition - 1;
    } else {
        zoneFirst = 0;
        zoneLast = 0;
    }

    tagNCOLREGION *best = 0;
    unsigned bestFirst = 0;
    unsigned bestLast = 0;
    int bestCost = 0x7fffffff;
    for (unsigned i = 1; i <= tls_f6b8; ++i) {
        tagNCOLLIFETIME *life = &tls_f640[i];
        if (life->flags & LIFE_FOLDED)
            continue;
        for (tagNCOLREGION *region = life->regions; region; region = region->next) {
            tagSYM *reg = region->reg;
            if (!reg || !TestBit(regs, reg->index))
                continue;
            unsigned flags = life->flags;
            if (!(flags & LIFE_DONE)) {
                if (region->first >= first || region->last <= last)
                    continue;
            }
            tagNCOLTUPRGN *window;
            for (window = region->ranges; window; window = window->next)
                if (window->start <= first && window->end >= last)
                    break;
            if (!window)
                continue;
            // The owner must not touch its register in the window.
            if (FirstInWindow(region->defs, first, last))
                continue;
            if (FirstInWindow(region->uses, first, last))
                continue;
            if (tls_f650[first] == tls_f650[last]) {
                unsigned p;
                for (p = first; p <= last; ++p)
                    if ((tls_f654[p]->flags & TUPLE_IS_INSTR) && Tuple::FindSrcRegInterf(tls_f654[p], reg))
                        break;
                if (p <= last)
                    continue;
            }
            unsigned availFirst = 0;
            unsigned availLast = ~0u;
            if (reg->Size() < size) {
                // A wider register is needed: the bits the owner does not hold have to be free as well.
                tagSYM *wide = NColDesiredReg(reg, size, useable);
                tagSYM *alias;
                for (alias = reg->widest; alias; alias = alias->nextAlias) {
                    if (Overlap(alias, wide) && !Overlap(alias, reg)) {
                        tagNCOLTUPRGN *avail = NColFindFirstOverlappingAvailRegion(alias, first, last);
                        if (!avail || avail->start > first || avail->end < last)
                            break;
                        if (avail->start > availFirst)
                            availFirst = avail->start;
                        if (avail->end < availLast)
                            availLast = avail->end;
                    }
                }
                if (alias)
                    continue;
            }

            // The gap: from the owner's last appearance before the window to its next one after it.
            unsigned before = 0;
            tagNCOLTUPNUMLIST *next;
            for (next = life->appears; next; next = next->next) {
                if (next->position > first)
                    break;
                before = next->position;
            }
            unsigned lo = before ? before + 1 : region->first;
            for (tagLOOP *loop = tls_f64c[tls_f650[lo]]->loop; loop; loop = tls_f64c[tls_f650[lo]]->loop) {
                // Not inside a loop that ends before the window.
                tagBLOCK *block = loop->lastBlock;
                if (loop->flags & 1) {
                    while (block->next && LgIsParentLoop(loop, block->next->loop))
                        block = block->next;
                }
                unsigned end = tls_f648[block->number + 1].firstPosition;
                if (end >= first)
                    break;
                lo = end;
            }
            unsigned hi = next ? next->position - 1 : region->last;
            if (lo < availFirst)
                lo = availFirst;
            if (hi > availLast)
                hi = availLast;
            tagNCOLTUPRGN *range;
            for (range = window; range->end < hi; range = range->next) {
                if (!range->next || range->end + 1 != range->next->start) {
                    hi = range->end;
                    break;
                }
            }
            for (range = window; range->start > lo; range = range->prev) {
                if (!range->prev || range->start - 1 != range->prev->end) {
                    lo = range->start;
                    break;
                }
            }

            // What it costs: a store after each definition that reaches the window, nothing when the value is easy to
            // make again.
            int cost = 0;
            int again = 0;
            if (!(flags & LIFE_NO_FOLD) && life->defs && !life->defs->next) {
                unsigned def = life->defs->position;
                if (NColEasyRecalc(def)) {
                    cost = -1;
                    again = 1;
                } else if (NColCanRecalc(life, def) && NColShouldRecalc(def, sym)) {
                    load.position = hi;
                    again = NColLoadCanBeRecalcd(life, &load, def);
                }
            }
            if (!again) {
                for (tagNCOLTUPNUMLIST *def = life->defs; def; def = def->next) {
                    if (SbvTestBit(life->stored, def->position) || !NColPointReachesPoint(def->position, first))
                        continue;
                    tagNCOLTUPNUMLIST *later;
                    for (later = def->next; later; later = later->next) {
                        if (later->position <= first &&
                            (tls_f650[def->position] == tls_f650[later->position] ||
                             NColBlPostDominatesBl(tls_f650[later->position], tls_f650[def->position])))
                            break;
                    }
                    if (!later)
                        cost += 1 << tls_f674[def->position];
                }
            }

            // A gap over the whole hot zone first, then the cheapest, then the longest.
            int spans = lo < zoneFirst && hi > zoneLast;
            int bestSpans = bestFirst < zoneFirst && bestLast > zoneLast;
            if (!spans && bestSpans)
                continue;
            if ((spans && !bestSpans) || cost < bestCost || (cost == bestCost && hi - lo > bestLast - bestFirst)) {
                bestCost = cost;
                best = region;
                bestFirst = lo;
                bestLast = hi;
                *owner = life;
            }
        }
    }
    SbvFree(regs);
    *gapFirst = bestFirst;
    *gapLast = bestLast;
    return best;
}
