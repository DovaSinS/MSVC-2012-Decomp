// Updating how often each register is used, and folding or spilling the values.
#include "fleet/ncolor_internal_s003.h"

struct tagSYM;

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
    tagNCOLTUPNUMLIST *field_14;                    // 0x14
    tagNCOLTUPNUMLIST *field_18;                    // 0x18
    tagSYM *physreg;                                // 0x1c
    char pad2[0x18];
    unsigned char flags;                            // 0x38
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8
    char pad[0x14];
    tagBV *field_20;                                // 0x20
    char pad2[0x28];
    unsigned flags;                                 // 0x4c
};

extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

int NColIsFoldableSingleton(tagNCOLREGION *, tagNCOLLIFETIME *);
void NColUpdatePhysregAvail(tagSYM *, tagNCOLREGION *, tagNCOLLIFETIME *, int, int);
int NColOnlySingletonTupRgns(tagNCOLREGION *);
void NColDoReplaceWithMem(tagNCOLREGION *, tagSYM *, tagNCOLLIFETIME *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x10069e00 open 88% other: the build merges the two tests of the region flags into one with 0x22; the original keeps two and stands in profile order; the fifth argument of NColUpdatePhysregAvail is one nobody reads
void NColUpdateRegisterUsage(tagNCOLLIFETIME *life)
{
    tagSYM *sym = life->sym;
    tagNCOLREGION *region = life->regions;
    if (tls_dcf4 && !FWvmSafe) {
        for (; region; region = region->next) {
            tagSYM *physreg = region->physreg;
            if (!physreg)
                continue;
            if (!(region->flags & 0x20)) if (!(region->flags & 2)) if (
                (!region->ranges->next || (!region->field_14 && NColOnlySingletonTupRgns(region)))) {
                unsigned start = region->ranges->start;
                if (tls_f650[start] == tls_f650[region->ranges->end] && (tls_f654[start]->flags & TUPLE_IS_INSTR) &&
                    NColIsFoldableSingleton(region, life) &&
                    (region->field_18 || SbvTestBit(life->field_20, region->field_14->position))) {
                    NColDoReplaceWithMem(region, sym, life);
                    region->physreg = 0;
                    life->flags |= 4;
                    continue;
                }
            }
            NColUpdatePhysregAvail(physreg, region, life, 0, 0);
        }
    } else {
        for (; region; region = region->next)
            if (region->physreg)
                NColUpdatePhysregAvail(region->physreg, region, life, 0, 0);
    }
}
