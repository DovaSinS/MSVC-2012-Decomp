#include "fleet/pogo_s021.h"

// Remove a call tuple and its argument tuples from the profile data.
// @ 0x10207ce0 open frame: the original adds push ebp/ecx and reads the kind mask with and eax,6, the build uses test al,6
void __fastcall PogoTupRemoveCallAndArgs(Tuple *t)
{
    for (Tuple *arg = t->src->next; arg; arg = arg->next) {
        if ((1 << arg->kind) & 6)
            Tuple::Remove(*(Tuple **)((char *)arg->field_24 + 0x18), 0);
    }
    Tuple::Remove(t, 0);
}

// Whether a symbol might be inlined at its entry point.
// @ 0x102055c0 open other: the original uses lea ecx,[ecx+0x50] for the nested this, the build uses add ecx,0x50
int __fastcall PogoMightInline(tagSYMBOL *sym)
{
    if (InlMightInlineEntry(sym, 0) && !(sym->field_20 & 0x80)) {
        if (sym->field_34 != 4 || !(sym->field_3b & 0x8000) ||
            !sym->bui->get_ipIsNoReturn())
            return 1;
    }
    return 0;
}
