#include "decls.h"

// @ 0x10172e00 forced 0,1,2,6,7,9,3,4,5,8
int __fastcall LurLinearStrideOverhead(Tuple *t, tagLOOP *loop)
{
    Tuple *first = loop->lur->field_4c;
    if (!Tuple::CmpInstrs(t, first) || !Tuple::CmpInstrs(t, first->next))
        return 1;
    for (StrideEntry *e = (StrideEntry *)loop->field_44; e; e = e->next) {
        Tuple *r = e->field_8;
        if (!Tuple::CmpInstrs(t, r) || !Tuple::CmpInstrs(t, r->next))
            return 1;
    }
    return 0;
}
