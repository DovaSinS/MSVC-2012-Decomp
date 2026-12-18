// Replacing a leaf in a reference instruction.
#include "fleet/tuple_s045.h"

// @ 0x101e7950 open regalloc: the original keeps the tuple in eax/edi across calls and saves src and the argument in stack slots [ebp-8] and [ebp-4]; this compiler picks different registers and slots. No /O or ltcg setting changed it.
Tuple * __fastcall Tuple::ReplaceRefInstrLeaf(Tuple *t, Tuple *a, Tuple *b)
{
    (void)b;
    Tuple *ref = t->src;
    if (!ref || !(ref->flags & 1))
        return t;
    Tuple *leaf = (Tuple *)ref->block;
    if (!leaf)
        return t;
    Tuple *next = leaf->next;
    if (CmpLeafs(leaf, a))
        return t;
    Tuple *other = leaf->prev;
    ReplaceSrc(ref, leaf, next);
    ChangeLeafType(other, a->type);
    Tuple *result = next;
    if (!result) {
        ref = ref->next;
        if (!ref)
            return t;
        ReplaceSrc(t, ref, b);
    }
    return result;
}
