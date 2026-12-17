// Preparing the flow graph for trace formation.
#include "pogo.h"

// @ 0x10215480 open regalloc: TLS setup keeps 1 in ebx across calls in the original; the dominator-walk loop and the
// final weight loop use different block/arc fields than the ones reconstructed here.
void __fastcall PogoOptPrepTraceFormation(tagFUNC *func)
{
    // Move a 0x59e tuple that sits immediately before a label to after that label.
    for (Tuple *t = func->flow->firstBlock->firstTuple; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode == 0x59e) {
            Tuple *next = t->next;
            if (next && next->kind == 0x1a) {
                Tuple::MoveAfter(next, t);
                t = next;
            }
        }
    }

    int one = 1;
    tls_dc54 = one;
    FgBuildFlowGraphMinimal(func, false);
    tls_dc54 = 0;

    unsigned flags = func->flags;
    if (flags & 0xa00000) {
        RgnPropagateRegionsThruFlowGraph(func);
        RgnRethreadRegions(func, 0);
    } else {
        RgnPropagateRegionsThruFlowGraph(func);
        if (flags & 0x4000000)
            RgnRethreadRegions(func, 0);
        else {
            RgnRethreadRegions(func, one);
            tls_dc54 = one;
            FgBuildFlowGraphMinimal(func, false);
            tls_dc54 = 0;
        }
    }

    if (tls_1073c) {
        PogoOptCanonFlowGraph(func);
        FgFindDominatorsGraph(func->flow);

        tagBLOCK *b = func->flow->firstBlock;
        while (b) {
            b->field_18 |= one;
            if (b == func->flow->lastBlock) {
                func->field_fc = b;
                break;
            }
            b = b->next;
        }
        if (!func->field_fc) {
            b = func->flow->firstBlock;
            while (b && b->next) {
                b->field_18 |= one;
                b = b->next;
            }
            func->field_fc = b;
        }
        tagBLOCK *f = func->field_fc;
        if (f && f != func->flow->lastBlock)
            f->field_18 |= one;
    }

    for (tagBLOCK *b = func->flow->firstBlock; b; b = b->next) {
        tagARC *a = b->successors;
        if (!a || a->next)
            continue;
        tagBLOCK *s = a->dest;
        if (!s || !s->successors || s->successors->next)
            continue;
        tagBLOCK *p = s->successors->dest;
        if (!p)
            continue;
        if (s->weightLo > b->weightLo && p->weightLo > s->weightLo)
            b->field_18 |= 0x100000;
    }
}
