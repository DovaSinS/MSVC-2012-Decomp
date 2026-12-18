// Recording one scatter/gather copy in the DDS list.
#include "pool.h"

struct tagSYM {
    char field_0[0x38];
    void *dds;                                      // 0x38
};

struct DdsNode {
    tagSYM *first;                                  // 0x0
    tagSYM *second;                                 // 0x4
    tagSYM *third;                                  // 0x8
    DdsNode *next;                                  // 0xc
};

extern __declspec(thread) DdsNode *tls_f6cc;        // the head of the list

// @ 0x1017ae70 exact
void NColDdsConsider(tagSYM *sym, tagSYM *second, tagSYM *third)
{
    DdsNode *node = (DdsNode *)getmem(8, sizeof(DdsNode));
    node->first = sym;
    node->second = second;
    node->third = third;
    node->next = tls_f6cc;
    tls_f6cc = node;
    sym->dds = node;
}
