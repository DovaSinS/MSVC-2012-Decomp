#include "symtab.h"

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};

enum PutSymFlags { PUT_DEFAULT = 0 };
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
tagSYMBOL *symtablook(tagMOD *, tagSYMTAB *, unsigned long);
tagSYMBOL *symlook(unsigned long, tagMOD *);
initil *put_init(initil *, tagSYMBOL *);
extern __declspec(thread) initil *tls_444;

// @ 0x101a77a0 exact
tagSYMBOL *putsym(tagSYMTAB *table, tagSYMBOL *sym)
{
    return putsym(table, sym, PUT_DEFAULT);
}

// @ 0x1012d410 exact
tagSYMBOL *symtablook(tagSYMTAB *table, unsigned long key)
{
    return symtablook((tagMOD *)tls_850, table, key);
}

// @ 0x10115b80 open schedule: the build restores init in ecx before moving the symlook result to edx; the original reverses the two moves
initil *put_init(initil *init)
{
    tagSYMBOL *symbol = symlook(init->value, (tagMOD *)tls_850);
    return put_init(init, symbol);
}

// @ 0x100fbe50 exact
void free_init(initil *init)
{
    while (init) {
        initil *item = init;
        init = item->subrecord;
        item->next = tls_444;
        tls_444 = item;
    }
}

// @ 0x100f48e0 forced 0,1,3,2,4
tagSYMBOL *SsrInitGetFirstSymbolic(tagSYMBOL *sym)
{
    if (sym->initializer) {
        initil *first = sym->initializer->subrecord;
        if (first->kind == 2 || first->kind == 0x14)
            return symlook(first->symbolKey, sym->module);
    }
    return 0;
}

// @ 0x101562c0 exact
int SsrIsInConst(tagSYMBOL *sym)
{
    return (sym->storageFlags & 0xe) == 8;
}

// @ 0x100f3350 open frame: the build tail-jumps instead of reserving a stack word around the removal call
void SsrRemoveFromDynamicInit(tagSYMBOL *sym)
{
    sym->flags &= ~0x4000u;
    SsrRemoveFromGAllocSymList(sym, &sym->initinfo->dynamicInit);
}

// @ 0x100f33d0 forced 0,1,2,3,5,4
tagSYMLIST *SsrRemoveFromSymList(tagSYMBOL *sym, tagSYMLIST **link)
{
    tagSYMLIST *item = *link;
    while (item && item->symbol != sym) {
        link = &item->next;
        item = item->next;
    }
    if (item) {
        tagSYMLIST *removed = *link;
        *link = removed->next;
        removed->next = 0;
    }
    return item;
}
