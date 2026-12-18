// Whether a load interferes with a physical register's live range.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct tagNCOLLOAD {
    char pad[0x14];
    void *field_14;                                 // 0x14
};

struct tagNCOLLIFETIME {
    char pad[0x14];
    int field_14;                                   // 0x14
};

struct LoadNode {
    char pad[0x2c];
    void *field_2c;                                 // 0x2c
};

extern __declspec(thread) tagBV *tls_f654[64];

int NColRegionPrior(tagNCOLLIFETIME *, unsigned *, unsigned);
int NColPhysregUseInRange(tagNCOLLIFETIME *, tagSYM *, unsigned, unsigned);

// @ 0x100ca2d0 open other: the original's 128 bytes include a region walk this body omits
int NColPhysregLoadInterf(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned position)
{
    LoadNode *n = (LoadNode *)tls_f654[position]->nodes;
    while (n) {
        if (n->field_2c) {
            tagNCOLREGION *prior = (tagNCOLREGION *)NColRegionPrior(life, &position,
                (unsigned)load->field_14);
            if (!prior || !prior->field_1c[0])
                return 0;
            if (!NColPhysregUseInRange(life, (tagSYM *)prior->field_1c[0],
                    (unsigned)load->field_14, position))
                return 0;
            return 1;
        }
        n = (LoadNode *)((char *)n + 4);
    }
    return 0;
}
