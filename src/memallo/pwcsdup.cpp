#include <string.h>
#pragma intrinsic(wcslen)
char *getmem(unsigned pool, unsigned size);

// Copies a wide string into a memory pool.
// @ 0x100ff8e0 exact
unsigned short *pwcsdup(const unsigned short *s, int pool)
{
    unsigned size = (wcslen((const wchar_t *)s) + 1) * sizeof(unsigned short);
    unsigned short *copy = (unsigned short *)getmem(pool, size);
    memcpy(copy, s, size);
    return copy;
}
