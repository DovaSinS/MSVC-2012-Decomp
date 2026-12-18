// Whether a value already being coloured can extend into another range.
#include "recon_common.h"
#include "fleet/tuple_s003.h"

struct ExtRegion {
    ExtRegion *next;                                // 0x0
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
    void *field_10;
    char pad[0xc];
};
struct ExtRange {
    void *field_0;
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

tagNCOLREGION *NColRegionPrior(tagNCOLLIFETIME *, unsigned, unsigned *);
int NColExternalFlowEntersRange(tagNCOLREGION *, unsigned, unsigned);
ExtRange *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColPhysregUseInRange(tagNCOLREGION *, unsigned, unsigned, tagSYM *);

// @ 0x100c8a70 open other: the region-prior walk and the two order comparisons need the region record's exact fields before the register choices settle
int NColCanExtendAlreadyProcessed(unsigned pos, tagNCOLLIFETIME *life, Tuple *a, tagNCOLLIFETIME *b)
{
    unsigned priorPos;
    tagNCOLREGION *prior = NColRegionPrior(life, pos, &priorPos);
    if (!prior)
        return 0;
    ExtRegion *region = (ExtRegion *)prior;
    if (!region->field_10)
        return 0;
    if (((unsigned short)a->type.bits & 0xfff) != ((unsigned short)region->field_10 & 0xfff))
        return 0;
    BlockData *bd = tls_f648 + pos;
    unsigned regA = *(unsigned *)((char *)tls_f650 + priorPos * 4);
    unsigned regB = *(unsigned *)((char *)tls_f650 + pos * 4);
    (void)regA; (void)regB;
    if (NColExternalFlowEntersRange(prior, priorPos, pos))
        return 0;
    ExtRange *found = NColFindFirstOverlappingAvailRegion((tagSYM *)region->field_10, priorPos, pos);
    if (!found || found->start > priorPos || found->end < pos)
        return 0;
    if (tls_f6dc)
        return 0;
    return !NColPhysregUseInRange(prior, priorPos, pos, (tagSYM *)b);
}
