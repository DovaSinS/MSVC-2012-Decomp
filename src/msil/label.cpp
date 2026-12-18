// MSIL label/offset list management.
#include "msil.h"

struct tagFUNC;
tagSYMBOL *__fastcall funcnewlabel(tagFUNC *f);

// @ 0x101f9ec0 open
// frame: original has two stack locals and keeps `offset` in ebx and the link pointer in edi; our compiler uses one local and different registers.
tagLABELOFFSETLIST *__fastcall MSILAddLabelOffset(tagLABELOFFSETLIST *list, unsigned offset, tagFUNC *func)
{
    tagLABELOFFSETLIST *p = list;
    tagLABELOFFSETLIST **link = &list;
    while (p) {
        if (p->offset == offset)
            return p;
        if (p->offset > offset)
            break;
        link = &p->next;
        p = p->next;
    }
    tagLABELOFFSETLIST *node = (tagLABELOFFSETLIST *)getmem(8, 0xc);
    node->offset = offset;
    tagSYMBOL *sym = funcnewlabel(func);
    node->label = Tuple::MakeLabel(sym);
    node->next = *link;
    *link = node;
    return list;
}
