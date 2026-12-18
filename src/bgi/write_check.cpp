// The name substituted for a failing function in a bounds-check message.
#include "fleet/bgi_s029.h"

// @ 0x101c97f0 exact
const char *__fastcall WriteCheckFailFunctionName(unsigned __int64 which)
{
    switch (which) {
    case 1:  return g_10027e2c;
    case 2:  return g_10027e48;
    case 4:  return g_10027e64;
    default: return g_10027e80;
    }
}
