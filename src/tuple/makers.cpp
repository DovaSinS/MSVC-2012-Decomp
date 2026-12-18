// Tuple constructors.
#include "fleet/tuple_s045.h"

__declspec(noinline) void * __fastcall Tuple::operator new(unsigned n, tagMEMPOOL pool) { (void)n; (void)pool; return 0; }

extern char g_1002bab4;               // the address of the TextConstTuple vtable
extern char g_1002ba68;               // the address of the SplitPointTuple vtable
extern int g_103f3878;
extern __declspec(thread) int tls_113ec;
extern __declspec(thread) unsigned short tls_dcbc;

// @ 0x101e77b0 open regalloc: the original saves ecx with push/pop ecx around the body and loads g_103f3878 into ecx before storing field_24; this compiler keeps text in edi and loads the global into ecx after the store. No /O or ltcg setting changed it. Otherwise the source matches (64 of 66 bytes).
Tuple * __fastcall Tuple::MakeTextConst(char *text)
{
    Tuple *newed = (Tuple *)Tuple::operator new(0x28, MP_HEAP);
    Tuple *t;
    if (newed) {
        t = newed;
        t->kind = 9;
        *(void **)t = (void *)&g_1002bab4;
    } else {
        t = 0;
    }
    t->opcode = MapOpcode(0x4fa);
    t->field_24 = (int)text;
    t->type.bits = g_103f3878;
    return t;
}

// @ 0x101e76e0 open regalloc: the original computes the TLS base and reg*100 before the first call, reaching the table with `add eax,8; add esi,[eax+0x113ec]`. This compiler defers the TLS load until after the call and uses edi for reg. No /O or ltcg setting changed it.
Tuple * __fastcall Tuple::MakePhysRegTmpVar(unsigned long reg, TupleType type)
{
    tagSYM *sym1 = SymMakeTmpVar(type);
    tagSYM *sym2 = (tagSYM *)((char *)tls_113ec + reg * 100);
    return MakeReg(0x4fb, type, sym1, sym2);
}

// @ 0x101e7750 open schedule: the original emits `mov eax,esi` (the return value) before loading the TLS line, this compiler emits it after the `mov [esi+0x20],cx` store. Both are 82 bytes; no /O or ltcg setting changed the order.
Tuple * __fastcall Tuple::MakeSplit(tagBV *bv)
{
    Tuple *newed = (Tuple *)Tuple::operator new(0x34, MP_HEAP);
    Tuple *t;
    if (newed) {
        t = newed;
        t->kind = 0x1b;
        *(void **)t = (void *)&g_1002ba68;
    } else {
        t = 0;
    }
    t->opcode = MapOpcode(0x594);
    Tuple *result = t;
    t->field_28 = (int)bv;
    t->line = tls_dcbc;
    return result;
}
