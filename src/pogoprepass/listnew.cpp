// Allocating a new data-set list node, reusing the first entry if possible.
#include <cstring>
#include "pool.h"

struct tagPOGODATASET {
    void *next;
    char rest[0x54];
};

template <class T>
T *__fastcall MscListNew(int count, T **listHead)
{
    // Reuse the head of the free list when there is one; both paths share the exit.
    T *result;
    if (listHead && *listHead) {
        T *node = *listHead;
        *listHead = (T *)node->next;
        memset(node, 0, sizeof(T));
        result = node;
    } else {
        result = (T *)getmem(20, sizeof(T));
    }
    return result;
}

// @ 0x10217440 exact
template tagPOGODATASET *__fastcall MscListNew<tagPOGODATASET>(int, tagPOGODATASET **);
