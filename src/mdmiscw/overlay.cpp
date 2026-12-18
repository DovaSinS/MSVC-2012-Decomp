// Local variable overlays in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

struct RegSym {
    RegSym *next;                                    // +0
    RegSym *candidate;                               // +0x34
    char field_38[8];
    unsigned offset;                                 // +0x40
    char field_44[4];
    unsigned size;                                   // +0x44
};

struct Overlay {
    RegSym *head;                                    // +0
    RegSym *list;                                    // +4
};

// @ 0x101f7290 open other: the original walks a chain at +0x34, not the list at +0
tagSYM *WvmExtractRegCandidates(tagSYM *head, tagSYM **out)
{
    RegSym *list = (RegSym *)head, *sorted = 0;
    while (list) {
        RegSym *cur = list;
        list = (RegSym *)cur->next;
        RegSym **link = &sorted;
        while (*link && (*link)->size >= cur->size)
            link = &(*link)->next;
        *(RegSym **)link = cur;
        cur->next = 0;
    }
    *out = (tagSYM *)sorted;
    return (tagSYM *)0;
}

// @ 0x101f84c0 open regalloc: the original keeps the overlay pointer in a callee-saved register
tagSYM *WvmReinsertRegCandidates(tagSYM *head, tagWVMOVERLAY *ov)
{
    if (ov) {
        RegSym *r = (RegSym *)*(void **)ov;
        *(void **)ov = r->candidate;
        if (r->candidate) {
            r->offset += r->candidate->offset;
            if (!r->candidate->candidate) {
                RegSym **link = &r;
                RegSym *p = (RegSym *)head;
                while (p && p->offset >= r->offset) {
                    link = &p->candidate;
                    p = p->candidate;
                }
                r->candidate = p;
                *link = r;
            }
        }
    }
    return head;
}
