// Simple constant folding: visit every instruction of every block and fold the
// expressions whose value a pass has recorded in the thread-local scratch cell.
#include "tuple.h"

extern __declspec(thread) unsigned char tls[0xde80];

void __fastcall GoptConstantFold(tagFUNC *func, void *blk);
void __fastcall GoptRebuildFlowGraph(tagFUNC *func, unsigned char rebuild);

struct tagBLOCK {
    tagBLOCK *next;
    void *field_4;
    void *incoming;
    void *outgoing;
    char field_10[8];
    unsigned flags18;
    Tuple *marker;                              // first instruction of the block
    Tuple *last;                                // sentinel just past the last
};

struct tagFUNC {
    char pad[8];
    struct { tagBLOCK *first; } *graph;
};

// @ 0x10061080 open layout: same calls and operands; the original builds the inner loop with the value of the last tuple cached in ebx and places the rebuild call out of line
void __fastcall GoptSimpleConstantFoldFunc(tagFUNC *func)
{
    for (tagBLOCK *blk = func->graph->first; blk; blk = blk->next) {
        if (blk->flags18 & 0x2000000)
            continue;
        Tuple *end = blk->last;
        Tuple *t = blk->marker->next;
        if (t == end)
            continue;
        for (;;) {
            Tuple *next = t->next;
            *(void **)&tls[0xde40] = next;
            unsigned char kind = t->kind;
            if (kind == 0xc) {
                GoptConstantFold(func, blk);
                t = (Tuple *)tls[0xde40];
                if (t == end)
                    break;
                continue;
            }
            if (kind == 0x12) {
                GoptRebuildFlowGraph(func, 0);
                return;
            }
            if (t->opcode == 0x550 && t->src->kind == 7) {
                GoptRebuildFlowGraph(func, 0);
                return;
            }
            t = next;
            if (t == end)
                break;
        }
    }
    if (tls[0xde50])
        GoptRebuildFlowGraph(func, 0);
}
