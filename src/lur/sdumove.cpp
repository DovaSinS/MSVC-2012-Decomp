// Move an SDU tree before a tuple and retarget the block field of its members.
#include "tuple.h"

struct tagBLOCK;
void __fastcall Unlink(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
void __fastcall LurSduMoveTreeBefore(Tuple *where, Tuple *t, tagBLOCK *block);

// @ 0x101aa3a0 open other: the unlink/insert, the block retarget and the recursive walk are present; the build's branch and block order differ
void __fastcall LurSduMoveTreeBefore(Tuple *where, Tuple *t, tagBLOCK *block)
{
    Unlink(t);
    InsertBefore(where, t);
    *(tagBLOCK **)((char *)t + 0x2c) = block;
    for (Tuple *p = t->src; p; p = p->next) {
        if ((1 << (unsigned)p->kind) & 6) {
            Tuple *sym = *(Tuple **)((char *)p + 0x24);
            Tuple *dep = *(Tuple **)((char *)sym + 0x18);
            if (dep)
                LurSduMoveTreeBefore(where, dep, block);
        }
    }
}
