// Small range classifiers.
#include "fleet/list_s050.h"

// Is this a character that may appear in the listing?
// @ 0x101d1640 exact
int utcIsPrint(int c)
{
    if ((unsigned)(c - 0x61) <= 0x19) return 1;
    if ((unsigned)(c - 0x41) <= 0x19) return 1;
    if ((unsigned)(c - 0x30) <= 9) return 1;
    if ((unsigned)(c - 0x21) <= 0xe) return 1;
    if ((unsigned)(c - 0x3a) <= 6) return 1;
    if ((unsigned)(c - 0x5b) <= 5) return 1;
    if ((unsigned)(c - 0x7b) <= 3) return 1;
    return c == 0x20;
}

// MASM size suffix for a listing value, by the size of the type in bytes.
// @ 0x101d0890 exact
char *LiSizeToMasmSz(unsigned v, int size)
{
    switch (size) {
    case 1: return g_100286f0;
    case 2: return g_100286f8;
    case 4: return g_10028700;
    case 8:
        if (v == 13) return g_10028708;
        return g_10028710;
    case 16: return (unsigned)(v - 17) <= 2 ? g_10028718 : 0;
    case 32: return (unsigned)(v - 20) <= 2 ? g_10028720 : 0;
    }
    return 0;
}
