// Spilling a value that was given a physical register.
#include "recon_common.h"

struct SpillLoad {
    void *field_0;
    unsigned field_4;
    unsigned field_8;
    void *field_c;
    unsigned field_10;
    unsigned field_14;
    void *field_18;
    unsigned field_1c;
    void *field_20;
    void *field_24;
};

unsigned MscGetCorrespondingXMMRegister(unsigned, unsigned);
int NColMdNoFoldBenefit(unsigned, unsigned, unsigned *);
int NColLoadCanBeRecalcd(tagNCOLREGION *, unsigned *, unsigned *, unsigned *, void *);
void NColFoldAwayRegion(tagNCOLREGION *, tagNCOLLIFETIME *, void *);

// @ 0x100ca950 open other: the two scans over the candidate table and the recalculation test need their exact signatures before the register choices settle
void NColSpillAllocatedReg(tagSYM *sym)
{
    unsigned slots[16];
    for (unsigned k = 0; k < 16; k++)
        slots[k] = 0;
    unsigned count = 1;
    unsigned step = 0x5c;
    NColCandidate *cand = tls_f640 + step / sizeof(NColCandidate);
    while (count <= (unsigned)tls_f6b8) {
        if (!cand->field_0) {
            SpillLoad *load = (SpillLoad *)cand->field_8;
            if (load && load->field_1c) {
                if (MscGetCorrespondingXMMRegister(load->field_1c, 0) == (unsigned)sym) {
                    unsigned reg = load->field_14;
                    tagBV **bvTable = (tagBV **)((char *)tls_state + 0xf654);
                    tagSYM *def = (tagSYM *)bvTable[reg];
                    tagNCOLREGION *region = (tagNCOLREGION *)((char *)def + 0x30);
                    if (!region || !NColMdNoFoldBenefit(region->field_8, reg, (unsigned *)slots)) {
                        if (!region || !NColLoadCanBeRecalcd(region, (unsigned *)slots, &reg,
                                                              (unsigned *)&load->field_20, load)) {
                            NColFoldAwayRegion(region, (tagNCOLLIFETIME *)def, 0);
                            load->field_1c = 0;
                        }
                    }
                }
            }
        }
        count++;
        step += 0x5c;
        cand = tls_f640 + step / sizeof(NColCandidate);
    }
}
