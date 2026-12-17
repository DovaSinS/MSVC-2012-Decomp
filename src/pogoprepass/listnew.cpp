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
    T *node = *listHead;
    if (node) {
        T *head = (T *)node->next;
        if (head) {
            *listHead = (T *)head->next;
            memset(head, 0, sizeof(T));
            return head;
        }
    }
    return (T *)getmem(20, sizeof(T));
}

// @ 0x10217440 open other: the original's tail is `push 0x58 / pop edx / push 0x14 / pop ecx / jmp getmem` with no epilogue; the build materialises the size into esi and calls getmem with a normal ret
template tagPOGODATASET *__fastcall MscListNew<tagPOGODATASET>(int, tagPOGODATASET **);
