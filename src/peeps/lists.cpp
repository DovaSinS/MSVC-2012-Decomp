// Tuplist helpers for the SSA peepholes.
#include "fleet/bgi_s028.h"

// @ 0x100825c0 forced 0,2,3,1
tagTUPLIST *__fastcall PpAllocateTuplist(tagTUPLIST **pp)
{
    tagTUPLIST *t = *pp;
    if (!t)
        t = (tagTUPLIST *)getmem(8, sizeof(tagTUPLIST));
    else
        *pp = t->next;
    return t;
}
