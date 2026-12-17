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
}
