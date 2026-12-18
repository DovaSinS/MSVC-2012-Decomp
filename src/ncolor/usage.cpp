// Updating how often each register is used, and folding or spilling the values.
#include "recon_common.h"

struct UseRange {
    UseRange *next;                                 // 0x0
    void *field_4;
    void *field_8;                                  // 0x8: a region
    unsigned field_c;
    void *field_10;
    unsigned field_14;
    unsigned field_18;
    void *region;                                   // 0x1c
    char pad[0x18];
    unsigned flags;                                 // 0x38
};

int NColIsFoldableSingleton(tagNCOLLIFETIME *, UseRange *);
void NColUpdatePhysregAvail(void *, unsigned, tagNCOLLIFETIME *);
int NColOnlySingletonTupRgns(tagNCOLREGION *);
void NColDoReplaceWithMem(UseRange *, tagNCOLLIFETIME *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x10069e00 open regalloc: the order of the foldable, singleton and spill tests and which value keeps the register differ; the callee signatures are not fully known
void NColUpdateRegisterUsage(tagNCOLLIFETIME *life)
{
    UseRange *range = (UseRange *)life->field_8;
    if (tls_dcf4 == 0 || FWvmSafe)
        return;
    while (range) {
        tagNCOLREGION *region = (tagNCOLREGION *)range->region;
        if (region) {
            if (!(range->flags & 0x20) && !(range->flags & 2)) {
                BlockData *bd = (BlockData *)range->field_10;
                if (bd->field_0 == 0 && tls_f654[bd->field_8] == tls_f654[bd->field_c]) {
                    tagNCOLPHYSREGAVAILS *av = (tagNCOLPHYSREGAVAILS *)tls_f654[bd->field_8];
                    if (av->field_8 & 1) {
                        if (!NColIsFoldableSingleton(life, range))
                            NColUpdatePhysregAvail(region, 0, life);
                        else
                            range->field_14 = 0;
                    }
                }
            }
            if (range->field_14 == 0 && NColOnlySingletonTupRgns(region)) {
                tagNCOLREGION *r = (tagNCOLREGION *)range->field_10;
                if (r) {
                    NCOLUSE *use = ((tagNCOLLIFETIME *)r)->defUse;
                    if (SbvTestBit(tls_f654[use->position], (unsigned long)use->next)) {
                        range->region = 0;
                        life->field_4c |= 4;
                    }
                }
            }
        }
        range = range->next;
    }
}
