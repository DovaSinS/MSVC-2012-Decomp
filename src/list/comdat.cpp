// COMDAT attribute names. The case order matches the jump table in the
// original; case 2 is deliberately first.
#include "fleet/list_s050.h"

// @ 0x101ce560 exact
char *LiComdatAttrib(unsigned char kind)
{
    switch (kind) {
    case 2: return g_10028408;
    case 1: return g_1002840c;
    case 3: return g_10028418;
    case 4: return g_10028424;
    case 5: return g_10028430;
    case 6: return g_1002843c;
    case 7: return g_10028444;
    case 8: return g_1002844c;
    }
    assert((const unsigned short *)g_10028460, 0x3b1);
}
