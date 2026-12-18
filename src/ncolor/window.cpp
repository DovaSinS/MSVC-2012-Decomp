// Adding a window of uses to a physical register's availability.
#include "recon_common.h"

struct WinRange {
    WinRange *next;                                 // 0x0
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct WinNode {
    WinNode *field_0;
    void *field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

// @ 0x100c6d40 open other: the inner loop over the per-physical-register slots and the allocation of a new availability node need the exact record fields before the register choices settle
void NColAddWindowToRegAvail(tagSYM *sym, unsigned first, unsigned last)
{
    WinRange *range = *(WinRange **)((char *)sym + 0xc);
    unsigned reg = first;
    BlockData *block = (BlockData *)tls_f650[reg];
    WinNode *node = (WinNode *)block;
    while (range) {
        if (range == (WinRange *)node) {
            range = range->next;
            continue;
        }
        if (range->start + range->end >= node->start + node->end) {
            range = range->next;
            continue;
        }
        unsigned slot = range->field_4;
        WinNode *found = (WinNode *)((char *)tls_f64c + slot * 0x16c);
        if (found->end == last) {
            range = range->next;
            continue;
        }
        if (found->start >= last) {
            WinNode *n = (WinNode *)getmem(8, 0x10);
            n->start = last;
            n->field_4 = (void *)found;
            n->end = last;
            n->field_0 = (WinNode *)found->field_0;
            found->field_0 = n;
            found->end = last;
            reg++;
        }
        range = range->next;
    }
    (void)first;
}
