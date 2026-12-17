// Looking up and maintaining the global registers.
#include "color.h"

// Remove every global register from the list whose flags say it is a split.
// @ 0x101bae80 exact
tagSYM *__fastcall RemoveSplitGlobregs(tagSYM *list)
{
    tagSYM *cur = list;
    while (cur) {
        tagSYM *next = cur->nextList;
        if (cur->flags & 2) {
            if (list == cur) {
                list = next;
                if (list)
                    list->prevList = 0;
            } else {
                cur->prevList->nextList = next;
                if (next)
                    next->prevList = cur->prevList;
            }
        }
        cur = next;
    }
    return list;
}

// Find the global register with the given number (hashed into the TLS table).
// @ 0x101b7460 open layout: epilogue shared after noreturn assert; compiler puts it before.
tagSYM *__fastcall ColGetGlobreg(unsigned long reg)
{
    tagSYM *sym = tls_ca20[reg & 0x3ff];
    for (;;) {
        if (sym->globalRegno == reg)
            return sym;
        sym = sym->classNext;
        if (!sym)
            break;
    }
    assert(g_100277b0, 0x1b15);
}

// @ 0x101b6a50 exact
void __fastcall AddPref(tagSYM *sym, tagSYM *pref)
{
    if (!sym->phys) {
        tagPref *p = sym->prefs;
        while (p && p->sym != pref)
            p = p->next;
        if (p) {
            p->count++;
        } else {
            tagPref *node = (tagPref *)getmem(8, 0xc);
            node->sym = pref;
            node->count = 1;
            node->next = sym->prefs;
            sym->prefs = node;
        }
    }
}
