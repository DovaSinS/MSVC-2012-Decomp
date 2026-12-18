// Vectoriser: control dependence.
#include "vect.h"
#include "flowblocks.h"

bool __fastcall VECT_BranchSpansStmt(tagBLOCK *a, tagBLOCK *b, Tuple *t);

// A loop's boundary record as stored in Tuple::field_3c.
struct VectLoopBoundary {
    char pad[0x28];
    tagBLOCK *field_28;
};

// A label/branch chain reached through a branch's source.
#pragma pack(push, 1)
struct VectBranchChain {
    char pad[0x37];
    Tuple *field_37;
};
#pragma pack(pop)

// @ 0x101a3fa0 open regalloc: the original keeps the target block in edx across FindBlock; ours spills it to a second stack slot
bool __fastcall VECT_ControlDependenceDistributable(Tuple *t, tagBLOCK *target)
{
    VectInfo *info = (VectInfo *)t->field_3c;
    tagBLOCK *end = (*(VectLoopBoundary **)((char *)info + 0x2c))->field_28;
    tagBLOCK *p = (*(VectLoopBoundary **)((char *)info + 0x24))->field_28;
    while (p != end) {
        if (p->number >= target->number)
            return true;
        Tuple *last = p->last;
        if (last->prev->kind == 0x11) {
            VectBranchChain *chain = (VectBranchChain *)last->prev->src->field_24;
            tagBLOCK *found = Tuple::FindBlock(chain->field_37);
            if (VECT_BranchSpansStmt(found, target, t))
                return false;
        }
        if (last->prev->kind == 0x1f) {
            // The threaded list holds a boundary record with the next block at +0x28.
            p = ((VectLoopBoundary *)last->prev->next)->field_28;
        } else {
            p = p->next;
        }
    }
    return false;
}
