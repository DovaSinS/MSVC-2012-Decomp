#include "fleet/p2dpc_s016.h"

extern char g_1003d9a0[];
extern char g_1003d9a4[];
extern char g_1003d9ac[];
extern char g_1003d9b4[];
extern char g_1003dfa4[];
extern char g_1003dfb0[];

// @ 0x1022d420 exact
void DPCCodeEmitter::GenBaseType(BASE_TYPE_ID_TYPE type)
{
    switch (type) {
    case 0:  text.Append(g_1003d9a4); break;
    case 1:  text.Append(g_1003d9a0); break;
    case 2:  text.Append(g_1003d9ac); break;
    case 3:  text.Append(g_1003dfa4); break;
    case 4:  text.Append(g_1003dfb0); break;
    default: text.Append(g_1003d9b4); break;
    }
}
