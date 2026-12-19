#include "symtab.h"

struct tagSYM {
    char field_0[12];
    tagSYM *base;
};
extern __declspec(thread) FESYMMAP tls_858;
void SymChangeAlignment(tagSYM *, unsigned char);
unsigned long MdmParamAlignment(tagSYMBOL *);
tagSYM *SSGetBESym(tagSYMBOL *);

// @ 0x10116fe0 open 89% regalloc: hash in edx instead of eax and TLS offset folded into the bucket load
void SsrChangeAlignment(tagSYMBOL *sym, unsigned char logAlignment)
{
    sym->alignmentLog2 = logAlignment;
    FESYMMAP *map = &tls_858;
    FESYMMAP::MapEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    tagSYM *be = entry ? entry->beSym : 0;
    if (be)
        SymChangeAlignment(be->base, sym->alignmentLog2 + 1);
}

static __forceinline unsigned char AlignmentLog(unsigned long size)
{
    unsigned count = 0;
    while (size >>= 1)
        ++count;
    return (unsigned char)count;
}

// @ 0x101173a0 open 100% regalloc: saves sym in edi instead of keeping ecx across MdmParamAlignment and SSGetBESym
void SsrAlignParam(tagSYMBOL *sym)
{
    unsigned long size = MdmParamAlignment(sym);
    if (sym->flags42 & 0x20) {
        sym->alignmentLog2 = AlignmentLog(size);
        if (SSGetBESym(sym))
            SymChangeAlignment(SSGetBESym(sym)->base, AlignmentLog(size) + 1);
    } else {
        SsrChangeAlignment(sym, AlignmentLog(size));
    }
}
