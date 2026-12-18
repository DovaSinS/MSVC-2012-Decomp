// The index of a tuple in the scheduler's prolog list, or -1 when it is not there.
#include "tuple.h"

// The list begins one slot into this thread-local array; the count is just past the array.
extern __declspec(thread) Tuple *tls_11c5c[20];
extern __declspec(thread) int tls_11cac;

// @ 0x100e6490 exact
int __fastcall SchmdProLogListIndex(Tuple *t)
{
    int i = 0;
    int count = tls_11cac;
    if (count <= 0)
        return -1;
    do {
        if (t == tls_11c5c[i])
            return i;
        ++i;
    } while (i < count);
    return -1;
}
