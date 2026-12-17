// Colouring and uncolouring of unsafe locals.
// build: ltcg
#include "bgi.h"

struct tagSYM;

// @ 0x101c5d20 open other: needs the address-taken walk
void __fastcall CheckFunctionAddressTaken(Tuple *t, Tuple *t2) { (void)t; (void)t2; }

// @ 0x101c59b0 open other: needs the fixup-symbol range-check logic
int __fastcall CanInsertRangeCheckForFixupSym(tagFUNC *fn, tagSYM *sym, Tuple *t, Tuple *t2, long long n)
{ (void)fn; (void)sym; (void)t; (void)t2; (void)n; return 0; }

// @ 0x101c5870 open other: needs the range-check logic
int __fastcall CanInsertRangeCheck(tagFUNC *fn, Tuple *t, Tuple *t2, long long n)
{ (void)fn; (void)t; (void)t2; (void)n; return 0; }

// @ 0x101c5ae0 open other: needs the symbol range-check logic
int __fastcall CanInsertRangeCheckForSym(tagFUNC *fn, tagSYM *sym, Tuple *t, Tuple *t2, long long n)
{ (void)fn; (void)sym; (void)t; (void)t2; (void)n; return 0; }

// @ 0x101c6680 open other: needs the local colouring walk
void __fastcall ColorUnsafeLocals(tagFUNC *fn, unsigned long long n, Tuple *t, Tuple *t2, int n2)
{ (void)fn; (void)n; (void)t; (void)t2; (void)n2; }

// @ 0x101c64c0 open other: needs the entry colouring walk
void __fastcall ColorOnEntry(tagFUNC *fn, _tag_NSYMLIST *a, _tag_NSYMLIST *b, _tag_NSYMLIST *c)
{ (void)fn; (void)a; (void)b; (void)c; }
// ColorLocals: the original passes `func` as `push ecx` because the callee does not read it.
#include "bgi.h"

extern int external_unknown();
__declspec(noinline) int ColorLocal(tagFUNC *func, tagSYMBOL *sym, int a, unsigned __int64 b, Tuple *t)
{
    int r = external_unknown();
    (void)func; (void)sym; (void)a; (void)b; (void)t;
    return r;
}

// @ 0x101c5fe0 open frame: LTCG outgoing-arg setup uses `sub esp,0xc` instead of the original's `push ecx`
void ColorLocals(tagFUNC *func, _tag_NSYMLIST *list, Tuple *t)
{
    for (tagSYMLIST *p = list->head; p; p = p->next)
        ColorLocal(func, p->sym, 0, 0, t);
// Colouring locals and inserting checks in control-flow graphs.
#include "bgi.h"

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
