// Breaking SDSU chains and computing local-symbol addresses.
#include "fleet/bgi_s029.h"

// @ 0x101c56b0 open regalloc: the original saves t with push ecx/pop ecx and uses edi for it, then branches on al with an extra mov ecx,esi before each call; the build keeps t in edi without the push and folds the ecx setup
void __fastcall BreakSDSUList(Tuple *t)
{
    Tuple *cur = t->next;
    while (cur) {
        if ((*(unsigned char *)((char *)cur + 0xd) & 1) && HasBrokenSDSUSrc(cur, t)) {
            unsigned char kind = cur->kind;
            if (kind == 0x11 && *(unsigned *)((char *)cur + 8) == 0x546)
                BreakBranchSDSU(cur);
            else if (kind == 0x12)
                BreakIntrinsicSDSU(cur, (Tuple *)0);
            else if (kind == 0xe)
                BreakCallSDSU(cur, (Tuple *)0);
            else
                BreakSrcSDSU(cur);
        }
        if (IsBlockBoundary(cur))
            break;
        cur = cur->next;
    }
}

// @ 0x101c3ad0 open regalloc: the original saves t in [ebp-4] and sym in ebx, builds the TupleType argument to MakeSym through push ecx/mov edi,esp, and uses esi for the address tuple across the branch; the build has no ebp locals and uses edi differently
Tuple *__fastcall AddressOfLocal(tagSYMBOL *sym, Tuple *t)
{
    tagSYM *besym = SSGetBESym(sym);
    Tuple *s = *(Tuple **)besym;
    TupleType ty = s->type;
    Tuple *e = MakeSym(0x4fc, ty, besym);
    Tuple::ChangeToAddress(e);
    Tuple *result = e;
    if (sym->b35 == 0x26) {
        TupleType etype = *(TupleType *)((char *)e + 0x10);
        Tuple *tmp = MakeTmpVar(etype);
        Tuple *u = MakeUnary(0x510, etype, tmp, e, InsertBefore);
        result = Copy(u, (Tuple *)0, 0);
    }
    return result;
}
