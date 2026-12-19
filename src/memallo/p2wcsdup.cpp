#include <string.h>
#pragma intrinsic(wcslen)
void *p2malloc(unsigned size);

// Copies a wide string to the heap.
// @ 0x100f7ac0 exact
unsigned short *p2wcsdup(const unsigned short *s)
{
    unsigned size = (wcslen((const wchar_t *)s) + 1) * sizeof(unsigned short);
    unsigned short *copy = (unsigned short *)p2malloc(size);
    memcpy(copy, s, size);
    return copy;
}
