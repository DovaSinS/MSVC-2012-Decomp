// Finding the defining symbol in a block.
#include "fleet/tuple_s045.h"

struct SymLeaf {
    int dummy;
    SymLeaf *next;
};

extern int FWvmSafe;
extern __declspec(thread) int tls_dcec;

// @ 0x101e7540 open other: the original tests a TLS flag and FWvmSafe before calling ItfPartialInterfSymLeaf, and decrements a limit in ebx; this compiler orders the checks differently and uses a different loop register. No /O or ltcg setting changed it.
Tuple * __fastcall Tuple::FindProperDefSymBBLimited(Tuple *t, tagSYM *sym, Tuple **out, int limit)
{
    (void)sym; (void)out; (void)limit;
    Tuple *p = (Tuple *)((char *)t + 0x18);
    int left = 0x7fffffff;
    for (;;) {
        if (p->kind == KIND_BLOCK)
            break;
        if (p->flags & 1) {
            Tuple *d = FindDstSym(p, sym);
            if (d)
                return d;
            if (tls_dcec != 0 || FWvmSafe != 0)
                break;
            SymLeaf *s = *(SymLeaf **)((char *)p + 0x34);
            if (s) {
                if (ItfPartialInterfSymLeaf((tagSYM *)s, p))
                    break;
                s = s->next;
            }
            if (!s && --left == 0)
                break;
        }
        p = p->prev;
        if (!p)
            return 0;
    }
    return p;
}
