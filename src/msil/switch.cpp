// MSIL switch: make a label and a switch tuple, then fill in the case list.
#include "fleet/tuple_s026.h"

// @ 0x10201190 open regalloc: the original reserves and fills the TupleType argument slot and keeps `where` in ecx across InsertBefore; this build reloads it and CSEs the duplicate push
Tuple * __fastcall MSILSwitch(Tuple *first, Tuple *second, Tuple *where,
                              tagFUNC *func, unsigned int count, tagLABELOFFSETLIST *list)
{
    Tuple *saved = first->prev;
    tagSYMBOL *sym = funcnewlabel(func);
    Tuple *label = Tuple::MakeLabel(sym);
    Tuple::InsertBefore(where, label);
    TupleType ty = first->type;
    Tuple *sw = Tuple::MakeSwitch(0x550, ty, first, label,
                                  where, &Tuple::InsertBefore, label);
    int n = 0;
    tagLABELOFFSETLIST *p = (tagLABELOFFSETLIST *)second;
    tagLABELOFFSETLIST *prev = 0;
    while (p) {
        tagLABELOFFSETLIST *next = p->next;
        p->next = prev;
        prev = p;
        ++n;
        p = next;
    }
    --n;
    if (n < 0)
        return saved;
    while (n >= 0) {
        tagLABELOFFSETLIST *node = prev;
        unsigned int field28 = node->field_28;
        prev = node->next;
        Tuple::Free((Tuple *)node);
        Tuple *target = MSILGetTargetLabel(list, field28 + count);
        Tuple::MakeCaseListNext(sw, target, n, n, (Tuple *)sw->field_40);
        --n;
    }
    return saved;
}
