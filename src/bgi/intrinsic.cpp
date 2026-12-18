// Safety tests for memory intrinsics and BLK intrinsics.
#include "fleet/bgi_s029.h"

// @ 0x101c88f0 open regalloc: the original computes the size in eax with ecx holding the sym and emits xor/eax/inc for the success return; the build computes it in ecx and uses setle al
int __fastcall MEMIntrinsicIsSafe(tagFUNC *fn, Tuple *t)
{
    Tuple *dst = t->src;
    Tuple *src = *(Tuple **)((char *)fn + 4);
    dst = (Tuple *)*(unsigned *)((char *)dst + 0x24);
    dst = (Tuple *)*(unsigned *)((char *)dst + 0x18);
    Tuple *d = (Tuple *)*(unsigned *)((char *)dst + 0x30);
    src = (Tuple *)*(unsigned *)((char *)src + 4);
    src = (Tuple *)*(unsigned *)((char *)src + 4);
    src = (Tuple *)*(unsigned *)((char *)src + 0x24);
    src = (Tuple *)*(unsigned *)((char *)src + 0x18);
    Tuple *s = (Tuple *)*(unsigned *)((char *)src + 0x30);
    if (*(unsigned char *)((char *)s + 0xc) != 7 || *(unsigned char *)((char *)d + 0xc) != 3)
        return 0;
    Tuple *da = (Tuple *)*(unsigned *)((char *)d + 0x24);
    tagSYM *sym = (tagSYM *)*(unsigned *)((char *)da + 0xc);
    int size = *(int *)((char *)da + 0x28) - sym->low_bound;
    if (size + *(int *)((char *)s + 0x28) > *(int *)((char *)sym + 0x24))
        return 0;
    int result = 1;
    return result;
}
