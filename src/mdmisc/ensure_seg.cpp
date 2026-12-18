// MdmEnsureSegNotIllegalEnd: checks a segment's end and inserts a synthetic operand where needed.
#include "internal.h"

struct tagFUNC {
    char pad[8];
};

extern const unsigned g_103fa80c;
extern const unsigned g_103fa814;
extern "C" tagREGION *__fastcall GetRegion(Tuple *t);

// @ 0x10105020 open other: the original's ud_link walk, spilled func and multi-entry cold area do not come out of the structured loop
void __fastcall MdmEnsureSegNotIllegalEnd(tagFUNC *func, Tuple *seg, Tuple *third)
{
    Tuple *found = 0;
    Tuple *p = seg;
    while (p && !(p->flags & 1) && p->kind != 0x1a)
        p = p->ud_link;
    if (!p) {
        p = third->ud_link;
    } else if (p->kind == 0x1a) {
        if (found)
            return;
        p = third->ud_link;
    }
    if (p && (p->opcode == 0x54e || p->opcode == 0x54d)) {
        if (!found)
            found = p;
    } else if (p && p->kind == 0xe) {
        Tuple *c = Tuple::MakeIntConst(*(TupleType *)&g_103fa80c, 3);
        Tuple *u = Tuple::MakeUnaryNoDst(0xfb, *(TupleType *)&g_103fa814, c,
                                          Tuple::InsertAfter, p);
        u->set_region((tagREGION *)p->block);
        u->field_2c = p->field_2c;
        p = u;
    }
    if (!p)
        return;
    tagREGION *r = GetRegion(p);
    if (!r)
        return;
    if (r->field_4 == 3) {
        Tuple *c = Tuple::MakeIntConst(*(TupleType *)&g_103fa80c, 3);
        Tuple *u = Tuple::MakeUnaryNoDst(0xfb, *(TupleType *)&g_103fa814, c,
                                          Tuple::InsertAfter, p);
        u->set_region((tagREGION *)func->pad);
        u->field_2c |= -1;
    }
}
