// Inserting source trees into the unroller's tuple stream (lur.obj).
#include "lur.h"

void __fastcall LurInsertTree(Tuple *tree);

struct SymWithTree { char pad_0[0x18]; Tuple *tree; };

// @ 0x1019c620 forced 0,1,3,4,2
void __fastcall LurInsertTreeForSrc(Tuple *where, Tuple *src)
{
    if (((1u << src->kind) & 6) != 0) {
        Tuple *tree = ((SymWithTree *)src->sym)->tree;
        if (tree) {
            Tuple::InsertBefore(where, tree);
            LurInsertTree(tree);
        }
    }
}
