// build: /Oi
// Take a node from the compiler's per-thread free list, or grow it.
#include <string.h>
#include "mod.h"

// @ 0x101d7100 exact
template <class T> T *MscListNew(int, T **free)
{
    T *node;
    if (free && *free) {
        node = *free;
        *free = node->next;
        memset(node, 0, sizeof(T));
    } else {
        node = (T *)getmem(4, sizeof(T));
    }
    return node;
}

template tagHASHBUCKET *MscListNew<tagHASHBUCKET>(int, tagHASHBUCKET **);
