// Float (base type 5) detection over the expression tree.
#include "fleet/tuple_s084.h"

bool __fastcall SduHasFloat(Tuple *);

// A tuple's field_24 points at a node holding the real tuple at 0x18.  The
// volatile keeps the null check as a compare against memory rather than a
// load into the argument register (the original's code shape).
struct SpecInfo {
    char field_0[0x18];
    Tuple * volatile tuple;             // 0x18
};

// @ 0x101e4620 exact
bool __fastcall SduHasFloat(Tuple *t)
{
    if ((t->type.bits & 0x1f000) == 0x5000)
        return true;
    for (Tuple *s = t->src; s; s = s->next) {
        if ((s->type.bits & 0x1f000) == 0x5000)
            return true;
        if ((1 << s->kind) & 6) {
            SpecInfo *info = (SpecInfo *)s->field_24;
            if (info->tuple && SduHasFloat(info->tuple))
                return true;
        }
    }
    return false;
}

struct tagFUNC;

// @ 0x101e4860 open other: 302-byte SDSU tree rewrite; too large to reconstruct from the disassembly
void __fastcall SduUnnestTrees(tagFUNC *)
{
}

// @ 0x101e4680 open other: 466-byte SDSU argument hoist with many nested tuple rewrites
int __fastcall SduHoistArgs(Tuple *, Tuple *, int)
{
    return 0;
}
