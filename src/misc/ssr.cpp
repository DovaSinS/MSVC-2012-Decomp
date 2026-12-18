// SSR-to-be-allocated helpers in misc.obj.
#include "fleet/tuple_s057.h"

extern void __fastcall MscRemoveSsrFromToBeAllocated(tagSYMBOL *sym);

// @ 0x101d6c70 open layout: the original has a shared trailing ret reached by jmp; the build folds it into each path
void __fastcall MscSwapSsrToBeAllocatedSegs(tagSYMBOL *a, tagSYMBOL *b)
{
    tagSYMBOL *p = *(tagSYMBOL **)((char *)a + 0xc);
    if (p == *(tagSYMBOL **)((char *)b + 0xc))
        return;
    if (!p)
        return;
    p = *(tagSYMBOL **)((char *)p + 0x47);
    while (p) {
        if (*(tagSYMBOL **)((char *)p + 4) == a) {
            *(tagSYMBOL **)((char *)p + 4) = b;
            MscRemoveSsrFromToBeAllocated(a);
            return;
        }
        p = *(tagSYMBOL **)p;
    }
}
