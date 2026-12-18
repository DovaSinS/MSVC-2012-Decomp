// BLK intrinsic safety test.
#include "fleet/bgi_s029.h"

// @ 0x101c4f60 open other: the word operand is at offset 0x40, not 0x48 as in IntrinsicWriteType; and the build uses setle where the original uses xor/inc before a shared return
int __fastcall BLKIntrinsicIsSafe(tagFUNC *fn, Tuple *t)
{
    Tuple *a = (Tuple *)*(unsigned *)((char *)t + 0x30);
    a = (Tuple *)*(unsigned *)((char *)a + 0x24);
    a = (Tuple *)*(unsigned *)((char *)a + 0x18);
    Tuple *d = (Tuple *)*(unsigned *)((char *)a + 0x30);
    Tuple *b = *(Tuple **)((char *)fn + 4);
    b = (Tuple *)*(unsigned *)((char *)b + 4);
    b = (Tuple *)*(unsigned *)((char *)b + 4);
    b = (Tuple *)*(unsigned *)((char *)b + 0x24);
    b = (Tuple *)*(unsigned *)((char *)b + 0x18);
    Tuple *s = (Tuple *)*(unsigned *)((char *)b + 0x30);
    if (*(unsigned char *)((char *)s + 0xc) != 7 || *(unsigned char *)((char *)d + 0xc) != 3)
        return 0;
    int size = (short)t->word48 * *(int *)((char *)s + 0x28);
    Tuple *da = (Tuple *)*(unsigned *)((char *)d + 0x24);
    tagSYM *sym = (tagSYM *)*(unsigned *)((char *)da + 0xc);
    if (size - sym->low_bound + *(int *)((char *)da + 0x28) > *(int *)((char *)sym + 0x24))
        return 0;
    return 1;
}
