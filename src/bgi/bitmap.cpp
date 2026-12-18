// Creating the bitmap references used by the buffer-overflow checker.
#include "fleet/bgi_s029.h"

struct NameEntry { char name[8]; };

// @ 0x101c6830 open other: the original has and esp,0xfffffff8 from an 8-byte-aligned argument to newnametabwithname and uses ebx for zero and esi for Symtab0; the build pushes edi for zero, uses eax, and has no stack realignment
void __fastcall CreateBitmapReferences()
{
    __declspec(align(8)) NameEntry entry;
    int zero = 0;
    char *tab = (char *)Symtab0;
    entry.name[0] = 0;
    g_103e797c = (int)newnametabwithname(g_10027d7c, (struct tagSYMTAB *)tab, zero, 1, zero, zero, 2, 4, 2, 8, 3);
    g_103e7980 = (int)newnametabwithname(g_10027d90, (struct tagSYMTAB *)tab, zero, 1, zero, zero, 2, 4, 2, 8, 3);
}
