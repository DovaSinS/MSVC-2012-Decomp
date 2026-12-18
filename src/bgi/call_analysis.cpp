// Analysing calls and instrumenting indirect calls.
#include "fleet/bgi_s029.h"

// @ 0x101c3b40 open regalloc: the original keeps the call symbol in ecx across get_nonimport and pushes [ecx+4] for WrapFunctionCall; the build keeps it in eax and loads the two arguments from eax
void __fastcall AnalyzeCall(tagFUNC *fn, Tuple *t)
{
    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
    if (!sym) {
        InsertIndirectCallCheck(fn, t);
        return;
    }
    if (!(sym->flags_3b & 0x400)) {
        InsertIndirectCallCheck(fn, t);
        return;
    }
    tagSYMBOL *real = get_nonimport(sym);
    if (!(real->flags_20 & 0x40000000)) {
        InsertIndirectCallCheck(fn, t);
        return;
    }
    WrapFunctionCall(fn, t, (Tuple *)real->field_30, real->name);
}
