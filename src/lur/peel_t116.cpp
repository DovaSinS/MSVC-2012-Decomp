// LurCreatePeelGuard: build the list of tuples used by a loop peel guard.

#include "lur.h"

struct PeelChain { char pad_0[0x18]; void *field_18; };
struct PeelBlock {
    char pad_0[0x1c];
    Tuple *field_1c;    // 0x1c
    PeelChain *field_20;// 0x20
};

Tuple *__fastcall CopyUniqueList(Tuple *list, Tuple *extra);
void __fastcall ChangeSDSUtoSDMU(Tuple *t);

// layout: the original reserves a 0x14-byte frame and keeps the two CopyUniqueList paths separate, one under the ChangeSDSUtoSDMU walk; the build shares them in one block and uses a 0x10-byte frame. The register assignment of block, anchor and saved first also differs.
// @ 0x10173250 open layout: the build shares the two CopyUniqueList paths and reserves the wrong frame
Tuple *__fastcall LurCreatePeelGuard(tagBLOCK *block, Tuple **out)
{
    PeelBlock *b = (PeelBlock *)block;
    Tuple *anchor = (Tuple *)((PeelChain *)b->field_20->field_18)->field_18;
    Tuple *hdr = b->field_1c;
    Tuple *first = 0;
    Tuple *savedPrev = 0;
    if (hdr->next != anchor) {
        first = hdr->next;
        Tuple *src = anchor->src;
        savedPrev = anchor->prev;
        while (src) {
            if (((1u << src->kind) & 6) != 0) {
                Tuple *sym = (Tuple *)src->sym;
                if (sym->prev)
                    ChangeSDSUtoSDMU(sym->prev);
            }
            src = src->next;
        }
        hdr->next = anchor;
        anchor->prev = hdr;
        Tuple *list = (Tuple *)b->field_20->field_18;
        Tuple *saved = list->next;
        list->next = 0;
        Tuple *copy = CopyUniqueList(hdr, 0);
        list->next = saved;
        if (first) {
            hdr->next = first;
            anchor->prev = savedPrev;
        }
        Tuple *tail = copy;
        while (tail->next)
            tail = tail->next;
        *out = tail;
        return copy;
    }
    Tuple *copy = CopyUniqueList(hdr, 0);
    Tuple *tail = copy;
    while (tail->next)
        tail = tail->next;
    *out = tail;
    return copy;
}
