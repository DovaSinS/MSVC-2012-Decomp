// Whether external flow enters a range of tups.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern __declspec(thread) unsigned tls_f650[1];
extern __declspec(thread) void *tls_f64c[1];
extern __declspec(thread) char *tls_f648;

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                                // 0
    int field_4;
    unsigned low;                                       // 8
    unsigned high;                                      // c
};
struct FlowNode { char pad[8]; void *field_8; FlowNode *next; };
struct Indexed { char pad[0xb8]; unsigned idx; };
struct BlockEntry { char pad[0x58]; unsigned position; };

// @ 0x100c8bd0 open regalloc: the original keeps the first tup bound in edi, the second in a stack local and the running index in esi, with three stack locals; this compiler assigns these to other registers and needs a fourth local, and lays the cold return-1 block out differently.
int __fastcall NColExternalFlowEntersRange(unsigned lo, unsigned hi, tagNCOLTUPRGN *range)
{
    unsigned first = tls_f650[lo] + 1;
    unsigned last = tls_f650[hi];
    if (first > last)
        return 0;
    for (unsigned i = first; i <= last; i++) {
        FlowNode *node = (FlowNode *)tls_f64c[i];
        if (!node)
            continue;
        void *p = node->field_8;
        if (!p)
            continue;
        unsigned idx = ((Indexed *)p)->idx;
        unsigned pos = ((BlockEntry *)(tls_f648 + idx * 0x34))->position - 1;
        if (pos >= lo && pos <= hi) {
            if (node->next)
                continue;
        }
        return 0;
    }
    if (!range)
        return 0;
    if (range->low == 0 && range->high == 0)
        return 0;
    return 1;
}
