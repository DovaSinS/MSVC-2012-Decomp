#include "ssa.h"

namespace PpSsaFoldMemOpEqNS {

bool __fastcall MatchPatternHelper(Tuple *, Tuple *, Tuple *&, Tuple *);

// @ 0x10185990 open frame: the original reserves one four-byte stack slot (push ecx / pop ecx) that the build drops; the rest of the body matches byte for byte.
bool __fastcall MatchPattern2(Tuple *t1, Tuple *t2, Tuple *&out)
{
    Tuple *src = t1->src;
    Tuple *n = src->next;
    if (!n || n->kind != 1)
        return false;
    SsaRegister *r = n->reg;
    if (!r || r->kind != 1)
        return false;
    return MatchPatternHelper(src, t2, out, src->next);
}

}
