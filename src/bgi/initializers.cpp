// Buffer guard initializers.
// build: ltcg
#include "fleet/bgi_main.h"
#include <intrin.h>

struct NSYMLIST_NODE { void *next; tagSYMBOL *sym; };
struct initil { int f0,f4,f8,fc; int field_10; int f14; initil *next; };

// @ 0x101c6890 open regalloc: the compiler puts the atomic counter in ecx and defers saving esi/edi past the early exit; the original keeps it in esi and saves both in the prologue
void __fastcall CreateFunctionInitializers(_tag_NSYMLIST *syms)
{
    NSYMLIST_NODE *n = (NSYMLIST_NODE *)syms->first;
    NSYMLIST_NODE *last = (NSYMLIST_NODE *)syms->last;
    if (!n)
        return;
    int id = _InterlockedExchangeAdd((volatile long *)&g_103e7984, 1);
    char *buf = (char *)getmem(4, 0x27);
    sprintf_s(buf, 0x27, (const char *)g_10016800, g_10027eec, id);
    tagSYMBOL *sym = CreateInitializerSymbol(buf, (tagSYMBOL *)g_103e7978,
                                             (long)(g_103e7990 * (int)n),
                                             (unsigned char)g_103e7990);
    initil *init = new_init(0);
    init->field_10 = *((int *)((char *)sym + 0x28));
    for (NSYMLIST_NODE *i = last; ; i = (NSYMLIST_NODE *)i->next) {
        InitCreateSymbolicSubrec((initil **)((char *)init + 4), i->sym, 0, 8, 2);
        if (!i->next)
            break;
    }
    put_init(init, (initil *)sym);
    putsym(Symtab0, sym, 0);
    SSMarkWasUsed(sym);
    AppendToModuleEmitList(sym, *(void **)((char *)sym + 8));
}
