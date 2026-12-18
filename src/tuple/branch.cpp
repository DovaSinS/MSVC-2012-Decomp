// Jump table targets.
#include "fleet/tuple_s045.h"

// @ 0x101e78e0 open regalloc: the original keeps `this` in edi, the label tuple in esi and the branch list in ebx across calls with a saved slot at [ebp-4]; this compiler allocates them differently. No /O or ltcg setting changed it.
void __fastcall Tuple::ReplaceJumpTableTarget(Tuple *t, Tuple *a, Tuple *b)
{
    Tuple *jump = FindNext(t, KIND_LABEL);
    if (!jump)
        return;
    Tuple *list = (Tuple *)t->block;
    if (jump->field_2c == list->field_2c && jump->src->opcode == 0x74) {
        Tuple *ref = jump->src;
        Tuple *targets = (Tuple *)ref->block;
        if (targets->field_24 == a->field_2c) {
            RemoveFromBranchList(t, targets);
            Free(targets);
            ref->block = (tagBLOCK *)MakeLabelRef(b, 0);
            AddToBranchList(t, ref, ref);
        }
    }
}
