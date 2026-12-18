// Final-lowering cleanup of the funclet list (finlower.obj).
#include "tuple.h"

struct LoRegion { char pad[4]; int field_4; char pad8[0x50]; unsigned char field_58; };
struct LoBlockSet { char pad[0x20]; Tuple *field_20; };
struct LoFuncBody { char pad[4]; LoBlockSet *field_4; };
struct tagFUNC {
    char pad[8];
    LoFuncBody *field_8;
    char pad_c[0x20];
    LoRegion *field_2c;
    char pad_30[0x40];
    int field_70;
};

// @ 0x10193c70 open other: the original removes two tuples from two lists in a profile-driven order not reproduced here.
void __fastcall LoFinalCleanupFunclet(tagFUNC *func)
{
    LoRegion *region = func->field_2c;
    if (region->field_4 == 5 || func->field_70 != 0x20 || (region->field_58 & 3))
        return;
    LoFuncBody *body = func->field_8;
    Tuple *t = body->field_4->field_20;
    if (t) {
        if (t->kind != 0xe)
            Tuple::Remove(t->src, 0);
        Tuple::Remove(t, 0);
    }
    Tuple *u = body->field_4->field_20;
    if (u) {
        if (u->opcode != 3)
            Tuple::Remove(u->src, 0);
        Tuple::Remove(u, 0);
    }
    func->field_70 = 0;
}
