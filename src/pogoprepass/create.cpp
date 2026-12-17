// Creating a data set: allocate enough room for the simple and value counts.
#include "pool.h"

struct tagPGDSIMPLECOUNTRECORD;

struct tagPGDDATA {
    char field_0[0x34];
    unsigned short field_34;
    unsigned short field_36;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPGDDATA *pgd;
};
#pragma pack(pop)

// @ 0x10218900 exact
tagPGDSIMPLECOUNTRECORD *__fastcall PogoPrepCreatePGDDataSet(tagCALLGRAPHNODE *node)
{
    return (tagPGDSIMPLECOUNTRECORD *)getmem(20, (node->pgd->field_36 + node->pgd->field_34) * 8);
}
