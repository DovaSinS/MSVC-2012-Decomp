// Looking up a symbol's number.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_ecec;

struct SymNumber {
    unsigned field_0;
    unsigned field_4;
    unsigned field_8;
};

// @ 0x101cca20 exact
unsigned ItfGetSymNum(tagSYM *sym)
{
    SymNumber *n = (SymNumber *)tls_ecec;
    for (;;) {
        if (!n)
            return 0;
        if (n->field_4 == (unsigned)sym)
            return n->field_8;
        n = (SymNumber *)n->field_0;
    }
}
