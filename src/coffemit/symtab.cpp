// Symbol-table access (coffemit.obj).
#include "coffemit.h"

struct tagCOFF_SYM { int field_0; };
template<class T> struct BTree { char pad[0x20]; unsigned count; T Find(unsigned); };
extern BTree<tagCOFF_SYM*>* g_103e6fe4;

// @ 0x101b6600 open frame: the original has an 8-byte-aligned frame (push ebp / and esp,-8) around the loop
void* __fastcall CoffGetSym(unsigned* idx, unsigned* out)
{
    for (;;) {
        if (*idx >= g_103e6fe4->count)
            break;
        tagCOFF_SYM* p = g_103e6fe4->Find(*idx);
        ++*idx;
        if (p->field_0 > 4)
            continue;
        *out = *idx - 1;
        return p;
    }
    return 0;
}
