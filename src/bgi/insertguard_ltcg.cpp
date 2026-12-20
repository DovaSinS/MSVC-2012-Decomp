// build: ltcg
// InsertGuardAfter (bgi.obj). The whole-program link knows that ShouldInsertGuard and SSGetBESym leave ecx (the
// symbol) alone, so the symbol stays in ecx over both calls. ShouldInsertGuard below is the real body
// (bgi/analysis.cpp, 0x101c8df0); SSGetBESym stands in for 0x1005fc70 (still open in
// p2symtab-accessors/attributes.cpp): like the original it only uses eax and edx.
#include "fleet/bgi_s028.h"

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};
extern __declspec(thread) BeSymMap tls_858;

__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymEntry *entry = tls_858.buckets[sym->field_28 & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

__declspec(noinline) int ShouldInsertGuard(tagSYMBOL *sym)
{
    tagSYMLIST *a = (tagSYMLIST *)tls_b960;
    tagSYMLIST *b = (tagSYMLIST *)tls_b964;
    if (sym == a->sym || sym == b->sym || sym == a->next->sym)
        return 0;
    return 1;
}

// @ 0x101c7430 open 85% other: ECX survives ShouldInsertGuard/SSGetBESym calls
void InsertGuardAfter(tagSYMBOL *sym, int)
{
    if (!ShouldInsertGuard(sym))
        return;
    tagSYM *info = SSGetBESym(sym);
    int off = sym->field_18 + info->field_24;
    unsigned pad = ((off + 15) & ~15) - off;
    if (pad >= 8)
        return;
    allotemp(8, 16);
}
