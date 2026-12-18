// Whether a value is live out of a region at a block's last position. The region holds sorted use windows;
// a use covering the position is checked against the supplied symbol's operand list.
#include "tuple.h"

struct tagNCOLBLOCKDATA {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    void *trace;
};

struct NColUse {
    NColUse *next;                              // 0
    int field_4;                                // 4
    unsigned lo;                                // 8
    unsigned hi;                                // 0xc
};

struct tagNCOLREGION {
    char pad[0x10];
    NColUse *uses;                              // 0x10
};

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;
extern __declspec(thread) Tuple **tls_f654;
int NColPhysregInOprList(Tuple *list, unsigned reg, tagSYM *sym);

// @ 0x100c98f0 open regalloc: the profiled build short-circuits an empty use list at the top, caches the use's
// regalloc: upper bound in ecx across the lower-bound test, and keeps two separate cold return blocks; the plain
// regalloc: build rotates the loop and folds all returns into one tail.
int __fastcall NColLiveOutInRegion(tagNCOLREGION *region, unsigned block, tagSYM *sym)
{
    unsigned pos = tls_f648[block + 1].field_24 - 1;
    if (!region->uses)
        return 1;
    for (NColUse *u = region->uses; u; u = u->next) {
        unsigned hi = u->hi;
        if (pos < u->lo)
            return 0;
        if (pos <= hi) {
            if (!sym)
                return 0;
            Tuple *t = tls_f654[pos];
            if (!(t->flags & 1))
                return 0;
            return !NColPhysregInOprList(t->dst, pos, sym);
        }
    }
    return 1;
}
