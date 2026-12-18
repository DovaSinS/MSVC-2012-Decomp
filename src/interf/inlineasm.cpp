// interf.obj: place inline-assumption markers around a call tree.
#include "internal.h"

extern int g_103e7a9c;
Tuple *__fastcall GetListTail(Tuple *t);
void SduMoveTreeBefore(Tuple *where, Tuple *t);

struct Marker {
    int field_0;
    Marker *next;              // +4
    int kind;                  // +8: 0x58d starts a group, 0x58e ends it
    char pad_0xc[0x30];
    Tuple *list;               // +0x3c
};
struct MarkerOwner { char pad_0[0x1c]; Marker *first; };
struct FuncOuter { MarkerOwner *owner; };

// @ 0x10052570 open other: needs the compiler's loop shape and register choices for the two marker kinds
void __fastcall ItfInlineAssumptions(tagFUNC *func)
{
    FuncOuter *outer = *(FuncOuter **)((char *)func + 8);
    Marker *m = outer->owner->first;
    while (m && m->kind != 0x58d)
        m = m->next;
    if (!m)
        return;
    Tuple *tail = GetListTail(m->list);
    if (!tail)
        return;
    if (tail->opcode == 0x58e) {
        TupleType type;
        type.bits = (unsigned)g_103e7a9c;
        Tuple *except = Tuple::MakeExcept(0x58d, type);
        Tuple::InsertBefore((Tuple *)m, except);
        SduMoveTreeBefore((Tuple *)m, tail);
    } else {
        SduMoveTreeBefore((Tuple *)m, tail->prev);
    }
}
