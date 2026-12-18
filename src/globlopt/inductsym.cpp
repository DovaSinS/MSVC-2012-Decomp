// Test whether a symbol has an induction-variable bit in the loop table.
#include "globopt.h"

struct InductNode {
    unsigned key;                               // +0
    unsigned field_4;                           // +4
    unsigned field_8;                           // +8
    InductNode *next;                           // +0xc
};

struct InductTable {
    InductNode *head;                           // +0
};

struct InnerState {
    char pad_0[0xdd84];
    InductTable *table;                         // +0xdd84
};
struct LookupState {
    char pad_0[8];
    InnerState inner;                           // +8
};
extern __declspec(thread) LookupState tls_0;

extern const unsigned __int64 BIT_masks[];

// @ 0x1010ff40 open regalloc: the original keeps the symbol index in esi and the table node in edx and has three separate return blocks; this build rotates them through edx/eax and merges the returns into `setne al`
unsigned char LoptIsInductionVariableSym(tagSYM *sym)
{
    unsigned idx = sym->field_20;
    InductNode *node = tls_0.inner.table->head;
    if (!node)
        return 0;
    unsigned bucket = idx & 0xffffffc0;
    while (node->key < bucket)
        node = node->next;
    if (node->key != bucket)
        return 0;
    unsigned bit = idx & 0x3f;
    unsigned __int64 mask = BIT_masks[bit];
    if (((unsigned)mask & node->field_4) | ((unsigned)(mask >> 32) & node->field_8))
        return 1;
    return 0;
}
