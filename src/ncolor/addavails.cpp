// Adding a value's availability to a physical register's list.
#include "recon_common.h"

struct AvailsHead {
    AvailsHead *next;
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
    char pad[0x10];
    unsigned field_20;
    unsigned field_24;
    unsigned field_28;
};
struct AvailNode {
    void *field_0;
    void *field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

AvailNode *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x100c7470 open other: the reload of the per-physical-register table and the overlap test decide the loop shape; the range record's fields are not fully known
tagNCOLPHYSREGAVAILS *NColAddToAvails(unsigned reg, unsigned a2, tagSYM *sym, tagNCOLPHYSREGAVAILS *avails)
{
    AvailsHead *list = (AvailsHead *)sym;
    if (!list || list == (AvailsHead *)avails)
        return avails;
    if (list->field_24 + list->field_28 >= avails->field_8 &&
        avails->field_8 >= list->field_24 + list->field_28)
        return avails;
    AvailNode *node = NColFindFirstOverlappingAvailRegion((tagSYM *)avails, a2, a2);
    AvailNode *joined = node;
    joined->start = list->start;
    joined->end = list->end;
    void *old = joined->field_0;
    AvailNode *n = (AvailNode *)getmem(8, 8);
    n->field_4 = (void *)joined;
    n->field_0 = old;
    n->start = (unsigned)list;
    n->end = a2;
    // Replace the old node in the per-physical-register table, then advance.
    unsigned slot = list->field_20;
    unsigned limit = (unsigned)tls_f690;
    unsigned i = 1;
    while (i < limit) {
        unsigned idx = i * 0x16c + slot;
        void *table = tls_f64c ? *((void **)tls_f64c + idx) : 0;
        if (table == old) {
            *((void **)tls_f64c + idx) = joined;
            i++;
            break;
        }
        i++;
    }
    return (tagNCOLPHYSREGAVAILS *)n->field_0;
}
