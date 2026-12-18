#include <string.h>
#pragma intrinsic(strlen)
enum tagMEMPOOL { POOL_0 };
char *getmem(unsigned pool, unsigned size);

// Copies a string into a memory pool.
// @ 0x101167b0 exact
char *pstrdup(const char *s, tagMEMPOOL pool)
{
    unsigned size = strlen(s) + 1;
    char *copy = getmem(pool, size);
    memcpy(copy, s, size);
    return copy;
}
