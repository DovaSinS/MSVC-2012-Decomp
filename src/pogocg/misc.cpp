// Miscellaneous pogocg functions.
#include "pogocg.h"

// @ 0x10207f20 open schedule: compiler rotates the tail walk into a link-pointer (tagSYMBOL**) loop (mov edx,[eax]/lea eax,[edx+0x80]/cmp [eax],0); original keeps a tagSYMBOL* loop (mov edx,eax/mov eax,[edx+0x80]/test eax,eax)
void __fastcall PogoCgAddImportEntries()
{
    tagSYMBOL *sym = g_103fa218;
    if (!sym)
        return;
    while (sym->field_80)
        sym = sym->field_80;
    sym->field_80 = Eentry_list.value;
    Eentry_list.value->field_84 = &sym->field_80;
    sym->field_84 = (tagSYMBOL **)&Eentry_list;
    Eentry_list.value = g_103fa218;
}

// @ 0x10209900 exact
void __fastcall PogoCgPrePassNoLTCG(tagSYMBOL *sym)
{
    tls_dd24 = sym;
    if (sym->flags_ae & 0x800)
        return;
    void *p = sym->field_8;
    tls_850 = p;
    tls_854 = *(void **)((char *)p + 4);
    startproc(sym);
    PogoFunctionInit(tls_dd24);
    dop2_GetInitialTuples();
    PogoCgPrePass(1);
    if (PogoMasterFlag.value == 2)
        PogoDbCloseFunction();
    *(unsigned *)((char *)tls_850 + 0x18) = 0;
    *(unsigned *)((char *)tls_850 + 0x1c) = 0;
    endproc();
    tls_dd24 = 0;
}

// @ 0x10208330 open frame: original reserves 4 bytes of stack with push ecx / pop ecx; also orders or-before-and
tagSYMBOL *__fastcall PogoCgDuplicateInternalSymbol(tagSYMBOL *sym)
{
    tagSYMBOL *dup = dupsym(sym, 4);
    *dup->field_84 = dup;
    tagSYMBOL *head = dup->field_80;
    if (head)
        head->field_84 = &dup->field_80;
    dup->field_aa = sym;
    sym->field_aa = dup;
    unsigned f = dup->flags_ae;
    f |= 8;
    f &= ~1;
    dup->flags_ae = f;
    SSSetKey(dup, newkey());
    dup->field_88 = _InterlockedIncrement((volatile long *)&ExtNumber);
    dup->field_a6 = 0;
    dup->field_3b = (dup->field_3b & 0xfffffe7f) | 0x60;
    SsrSegmap(dup, 0);
    return putsym((void *)Symtab0, dup, 0);
}
