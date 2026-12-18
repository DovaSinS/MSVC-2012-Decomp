// Adding a load record to a region: the record is prepended to the region's list, and a block load whose
// flags do not already say otherwise is marked with the extra bit.
#include "fleet/tuple_s003.h"

struct tagNCOLREGION {
    char pad[0x20];
    void *loads;                                // 0x20
};

struct NColLoad {
    NColLoad *next;                             // 0
    char pad_4[8];                              // 4
    unsigned field_c;                           // 0xc
    unsigned field_10;                          // 0x10
    unsigned field_14;                          // 0x14
    char pad_18[4];                             // 0x18
    unsigned flags;                             // 0x1c
};

extern __declspec(thread) Tuple **tls_f654;
char *getmem(unsigned pool, unsigned size);

// @ 0x100c9960 forced 0,1,3,2
void __fastcall NColAddLoad(tagNCOLREGION *region, unsigned a2, unsigned a3, unsigned a4, unsigned flags)
{
    NColLoad *node = (NColLoad *)getmem(8, 0x20);
    node->field_14 = a2;
    node->field_c = a3;
    node->field_10 = a4;
    node->flags = flags;
    node->next = (NColLoad *)region->loads;
    region->loads = node;
    if (!(flags & 9) && tls_f654[a2]->kind == KIND_BLOCK)
        node->flags |= 2;
}
