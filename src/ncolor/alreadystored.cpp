// Testing whether a definition is already stored in one of the lifetime's regions.
#include "fleet/tuple_s003.h"

struct tagNCOLLIFETIME { char pad[0x30]; Tuple *candidate; };
struct tagNCOLREGION;

extern "C" {
    int __fastcall sub_10067fe0(Tuple *, int);                       // MscIsTupCopy
    int __fastcall sub_100a2480(Tuple *, Tuple *);                   // CmpLeafs
    void *__fastcall sub_100c7b90(tagNCOLREGION *, unsigned);        // NColTupInRegion
}

// @ 0x100c65e0 open regalloc: the original keeps the lifetime's candidate tuple in ebx from the prologue and moves the "src is a coaligned leaf" block to a cold area; this compiler keeps the candidate in edi and inlines that block, and lays the two return-1 paths out differently.
int __fastcall NColDefIsAlreadyStored(Tuple *def, tagNCOLLIFETIME *life, tagNCOLREGION *region, unsigned pos)
{
    Tuple *candidate = life->candidate;
    if (!candidate)
        return 0;
    if (sub_10067fe0(def, 0) && def->dst->kind == 1) {
        unsigned char k = def->src->kind;
        if (k == 6 || k == 2) {
            if (!def->dst->next && !sub_100a2480(def->src, candidate))
                return 1;
        }
    }
    Tuple *next = def->next;
    unsigned nextpos = pos + 1;
    if (next->opcode != 0x577) {
        if (!sub_10067fe0(next, 0) || next->src->kind != 1)
            return 0;
        Tuple *d = next->dst;
        unsigned char k = d->kind;
        if (k != 2 && k != 6)
            return 0;
        if (!sub_100c7b90(region, nextpos) || sub_100a2480(d, candidate))
            return 0;
    } else {
        if (next->next || sub_100a2480(next, candidate))
            return 0;
    }
    return 1;
}
