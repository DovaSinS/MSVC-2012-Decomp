// Moving a load into a register whose availability changed.
#include "recon_common.h"

struct tagNCOLTUPRGN;
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColTupInOtherRegion(tagNCOLREGION *, unsigned);
int NColPhysregInOprList(void *, unsigned, tagSYM *);
void NColInsertTupRegion(tagNCOLREGION *, unsigned, unsigned);
void NColAddLoad(tagNCOLREGION *, unsigned, unsigned, tagSYM *, unsigned);

// @ 0x100c9a40 open other: the original's retry path tests the avail record's opcode-like field after its count and extra-field tests; the exact shape of that second test is not yet known
int NColRepositionLoad(tagSYM *sym, unsigned reg, unsigned a3, unsigned block,
                       tagNCOLLIFETIME *life, tagNCOLREGION *r1, tagNCOLREGION *r2)
{
    tagNCOLPHYSREGAVAILS *avail = (tagNCOLPHYSREGAVAILS *)tls_f654[reg];
    unsigned count = (unsigned char)avail->count;
    if (!((1u << count) & 0xa0000) || count != 0x11)
        return 0;
    if (!avail->field_3c)
        return 0;
    BlockData *bd = tls_f648 + block;
    tagNCOLPHYSREGAVAILS *next = (tagNCOLPHYSREGAVAILS *)tls_f654[bd->field_24 + 1];
    if (next->count != 0x1a)
        return 0;
    if (!NColFindFirstOverlappingAvailRegion(sym, reg, reg))
        return 0;
    if (NColTupInOtherRegion((tagNCOLREGION *)life->field_8, reg))
        return 0;
    if (NColTupInOtherRegion(r2, reg))
        return 0;
    if (NColPhysregInOprList(avail->field_30, reg, sym))
        return 0;
    NColInsertTupRegion(r1, reg, reg);
    NColAddLoad(r1, reg, 0, (tagSYM *)a3, 0x10);
    life->field_4c |= 0x100;
    return 1;
}
