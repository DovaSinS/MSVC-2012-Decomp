// LurRenameIvs: rename the induction variables of a loop.

#include "lur.h"

void __fastcall LurRenameInstr(tagLOOP *loop, Tuple *t, Tuple *a, int b, int c);
int __fastcall LurCanRenameSecondaryIV(Tuple *t);

struct RIVNode {
    char pad_0[0xc];
    Tuple *field_c;     // 0xc
    char pad_10[0x18];
    Tuple *field_28;    // 0x28
    Tuple *field_2c;    // 0x2c
};
struct RIVLur { char pad_0[0x44]; Tuple *field_44; Tuple *field_48; };

// frame: both rename loops and the secondary-IV check are present, but the build reserves one dword less frame
// and shares the two rename calls; the original also keeps the header and the secondary chain in different
// registers and emits a distinct epilogue for the early-exit path.
// @ 0x1008a910 open frame: the build reserves one dword less and shares the two rename calls
void __fastcall LurRenameIvs(tagLOOP *loop, Tuple *t, int amount)
{
    RIVLur *lur = (RIVLur *)loop->lur;
    if (!lur->field_44 || amount <= 0)
        return;
    Tuple *hdr = lur->field_48;
    if (!hdr)
        return;
    for (Tuple *s = t; s; s = s->next) {
        if (!(s->flags & TUPLE_IS_INSTR))
            continue;
        RIVNode *n = (RIVNode *)s;
        LurRenameInstr(loop, s, n->field_28, amount, (int)n->field_2c);
        for (Tuple *c = lur->field_44; c; c = ((RIVNode *)c)->field_c) {
            RIVNode *cn = (RIVNode *)c;
            if (!LurCanRenameSecondaryIV(c) || !cn->field_28)
                continue;
            LurRenameInstr(loop, c, cn->field_28, amount, (int)cn->field_2c);
        }
    }
}
