// Getting (or creating) the symbol a dereference refers to.
#include "internal.h"

struct DerefSym {
    char pad[0xc];
    DerefSym *next;                             // +0xc
    DerefSym *chain;                            // +0x10
    char pad2[0x14];
    int field_28;                               // +0x28
    tagSYM *owner;                              // +0x2c
};

DerefSym *__fastcall NewDerefSym(tagSYM *sym, long delta);

// @ 0x101a25f0 open layout: the original builds a chain of two new dereference symbols and links them into sym->field_38->field_c; the split profile moves two of its blocks into the cold area at 0x102a5fe0. This source has the same data flow but a different block layout.
tagSYM *__fastcall GetDerefSym(tagSYM *sym, long delta)
{
    DerefSym *head = (DerefSym *)sym->field_38;
    if (!head->next) {
        DerefSym *first = NewDerefSym(sym, delta);
        first->field_28 = -1;
        first->next = first;
        first->owner = sym;
        head->next = first;
    }
    DerefSym *second = NewDerefSym(sym, delta);
    DerefSym *cur = head->next;
    while (cur) {
        if (cur->field_28 == -1)
            break;
        cur = cur->chain;
    }
    second->next = head->next;
    second->owner = sym;
    if (cur)
        cur->chain = second;
    return (tagSYM *)head->next;
}
