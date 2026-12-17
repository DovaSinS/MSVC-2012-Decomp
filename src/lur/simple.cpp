#include "lur.h"

Tuple *__fastcall LurRenameInstr(Tuple *a, Tuple *b, int c, __int64 d);

// @ 0x101d3370 open  frame: original saves ecx across the call with an extra push/pop pair
void __fastcall LurRenameBackEdgeTest(tagLOOP *loop, Tuple *t, Tuple *other)
{
    Tuple *base = *(Tuple **)((char *)*(char **)((char *)*(char **)((char *)*(char **)((char *)loop + 0x18) + 0x20) + 0x18) + 0x18);
    struct Pair { int lo, hi; } v = { *(int *)((char *)t + 0x28), *(int *)((char *)t + 0x2c) };
    LurRenameInstr(base, other, 1, *(__int64 *)&v);
}

// @ 0x101d2620 exact
int __fastcall LurFindTuple(Tuple *t, Tuple **arr, int n)
{
    for (int i = 0; i < n; ++i) {
        if (t == arr[i])
            return 1;
    }
    return 0;
}
