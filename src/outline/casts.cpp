// Inserting casts for the arguments of an outlined function.
#include "fleet/tuple_s062.h"

struct tagFUNC {
    char pad_0[8];
    Tuple **field_8;
};

extern __declspec(thread) Tuple *tls_1157c;         // the tuple to insert

// @ 0x101de700 exact
void __fastcall OtlInsertProperArgumentCasts(tagFUNC *func)
{
    if (!tls_1157c)
        return;
    Tuple *t = Tuple::FindNext((Tuple *)(*func->field_8)->block, 0x17);
    t = Tuple::FindNextInstr(t);
    Tuple::InsertListAfter(t->prev, tls_1157c, 0);
}
