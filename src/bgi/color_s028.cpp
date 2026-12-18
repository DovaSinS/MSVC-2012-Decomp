// ColorLocals: the original passes `func` as `push ecx` because the callee does not read it.
#include "fleet/bgi_s028.h"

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
