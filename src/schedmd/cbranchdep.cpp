// Mark conditional-branch dependences: for the small range of branch opcodes, walk the candidate list and
// record the dependence kind on each candidate that reads the same condition-code register.
#include "tuple.h"

struct tagDAGNODE {
    char field_0[4];
    tagDAGNODE *link;                  // 0x04
    tagDAGNODE *list;                  // 0x08
    char field_c[4];
    int flags;                      // 0x10
    short kind;                     // 0x14
    char pad_16[6];
    Tuple *atom;                    // 0x1c
    char pad_20[0x20];
    unsigned char flags_40;         // 0x40
};

// @ 0x100e6fc0 open layout: the original's rare rejection cases sit in a cold block after the main loop; this source keeps them inline, so the block placement cannot match without forcing the layout.
void __fastcall SchmdFindCBranchDep(tagDAGNODE *first, tagDAGNODE *second)
{
    tagDAGNODE *subject = second->link;
    unsigned opcode = subject->atom->opcode;
    if (opcode < 0xff || opcode > 0x102)
        return;
    for (tagDAGNODE *p = subject->list; p; p = p->link) {
        if (p->flags & 1) {
            p->flags_40 |= 2;
            continue;
        }
        if (!(p->flags & 0x80000))
            continue;
        tagDAGNODE *port = p->list;
        if (!port || !(port->atom->flags & 1))
            continue;
        Tuple *a = subject->atom->src ? subject->atom->src->next : 0;
        Tuple *b = port->atom->dst;
        if (!a || !b)
            continue;
        if (a->kind == b->kind && a->field_28 == b->field_28) {
            port->flags_40 |= 2;
            p->flags |= 1;
            p->kind = 1;
        }
    }
}
