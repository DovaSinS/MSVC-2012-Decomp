// Colouring locals and inserting checks in control-flow graphs.
#include "fleet/bgi_s029.h"

// @ 0x101c5f80 open regalloc: the original keeps sym in esi across calls with one [ebp] push for the TupleType stack argument and uses ebx for size; the build spills fn into [ebp-8] and size into [ebp-4], needing an extra push ecx and leave
void __fastcall ColorLocal(tagFUNC *fn, tagSYMBOL *sym, int a3, unsigned __int64 a4, Tuple *t)
{
    tagSYM *besym = SSGetBESym(sym);
    int size = *(int *)((char *)*(unsigned *)((char *)besym + 0xc) + 0x24);
    Tuple *addr = AddressOfLocal(sym, t);
    int kind = 0;
    if (*(unsigned char *)((char *)besym + 8) == 5)
        kind = 1;
    MakeIntConst(*(TupleType *)&g_103e79ac, (__int64)(__int32)size);
    ColorMemory(fn, addr, t, a3, a4, (Tuple *)kind, MT_UNKNOWN);
}

// @ 0x101c5810 open regalloc: the original keeps fn in ebx, the end tuple in edi, and the iteration tuple in edx with a single [ebp-4] slot; the build needs two ebp slots and keeps fn in ebx but uses esi/edi differently
int __fastcall CFGInsertChecks(tagFUNC *fn)
{
    tagFUNC *saved = fn;
    Tuple *p = *(Tuple **)((char *)fn + 8);
    Tuple *first = *(Tuple **)((char *)p + 4);
    Tuple *end = *(Tuple **)((char *)first + 0x20);
    p = *(Tuple **)((char *)p);
    p = *(Tuple **)((char *)p + 0x1c);
    Tuple *cur = *(Tuple **)((char *)p + 4);
    int found = 0;
    while (cur != end) {
        Tuple *next = *(Tuple **)((char *)cur + 4);
        if (*(unsigned char *)((char *)cur + 0xd) & 1) {
            if (*(unsigned *)((char *)cur + 8) == 0x528) {
                found = 1;
                if (!IsInstructionList(fn, cur) && *(unsigned *)((char *)cur + 8) == 0x545)
                    AnalyzeCall(fn, cur);
            }
        }
        cur = next;
    }
    return found;
}
