// Handling the fold candidates of a lifetime.
#include "fleet/ncolor_internal_s003.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *home;                                   // 0xc
    char pad2[0x28];
    unsigned candidate;                             // 0x38
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};

struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *uses;                        // 0x14
    tagNCOLTUPNUMLIST *defs;                        // 0x18
    char pad2[8];
    unsigned start;                                 // 0x24
    unsigned end;                                   // 0x28
    char pad3[0xc];
    unsigned flags;                                 // 0x38
    int field_3c;
};

struct tagNCOLLIFETIME {
    char pad[8];
    tagNCOLREGION *regions;                         // 0x8
    char pad2[0x14];
    tagBV *field_20;                                // 0x20
    char pad3[0x28];
    unsigned flags;                                 // 0x4c
    char pad4[0xc];
};

struct tagNCOLUSEBENEFITS;
extern __declspec(thread) tagNCOLLIFETIME *tls_f640;    // one per candidate

char *getmem(unsigned pool, unsigned size);
unsigned char SbvTestBit(tagBV *, unsigned long);
void NColRemoveUse(tagNCOLLIFETIME *, unsigned);
tagNCOLREGION *NColProcessCandidateRegion(tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLREGION *, tagNCOLUSEBENEFITS *, Tuple *, int);

// @ 0x10199090 open 86% frame: 0x28 bytes of locals against 0x20: the original keeps the position in edx across NColRemoveUse, which the whole-program link knows leaves it alone; the blocks also stand in profile order
void NColHandleFolds(tagNCOLLIFETIME *life)
{
    tagNCOLREGION *prev = 0;
    for (tagNCOLREGION *region = life->regions; region; region = region->next) {
        tagNCOLREGION *cur = region;
        tagNCOLTUPNUMLIST *use = region->uses;
        if (use && (region->flags & 1)) {
            tagNCOLREGION *folded = 0;
            tagNCOLTUPRGN *last;
            do {
                unsigned position = use->position;
                if (SbvTestBit(life->field_20, position)) {
                    if (!folded) {
                        if (!region->defs) {
                            // Nothing defines the value here: the region itself becomes the folded one.
                            region->flags = 0;
                            folded = region;
                            cur = prev;
                            if (prev)
                                prev->next = region->next;
                            else
                                life->regions = region->next;
                        } else {
                            folded = (tagNCOLREGION *)getmem(8, sizeof(tagNCOLREGION));
                        }
                        folded->start = ~0u;
                        folded->end = 0;
                        last = 0;
                    }
                    tagNCOLTUPRGN *range = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
                    if (last)
                        last->next = range;
                    else
                        folded->ranges = range;
                    range->next = 0;
                    range->start = position;
                    range->end = position;
                    if (position < folded->start)
                        folded->start = position;
                    if (position > folded->end)
                        folded->end = position;
                    last = range;
                } else {
                    for (Tuple *t = tls_f654[position]->src; t; t = t->next)
                        if (t->kind == KIND_REG)
                            NColRemoveUse(&tls_f640[((tagSYM *)t->field_24)->home->candidate], position);
                }
                use = use->next;
            } while (use);
            if (folded) {
                if (folded != region) {
                    folded->uses = region->uses;
                    region->uses = 0;
                }
                NColProcessCandidateRegion(life, folded, 0, 0, 0, 0);
                folded->next = life->regions;
                life->flags |= 0x100;
                life->regions = folded;
            }
        }
        prev = cur;
    }
}
