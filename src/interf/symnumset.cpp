// Giving a symbol its number, and the list that remembers it.
#include "internal.h"

char *getmem(unsigned pool, unsigned size);

extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_ecec;          // the list of symbol numbers

struct SymNumber {
    SymNumber *next;
    unsigned sym;
    unsigned number;
};

// @ 0x100714a0 forced 0,3,4,1,2,6,7,5
void ItfSetSymNum(tagSYM *sym, unsigned number)
{
    sym->field_3c = (tagSYM *)number;
    SymNumber *n = (SymNumber *)tls_ecec;
    while (n) {
        if (n->sym == (unsigned)sym) {
            n->number = number;
            return;
        }
        n = n->next;
    }
    n = (SymNumber *)getmem(0, 12);
    n->sym = (unsigned)sym;
    n->number = number;
    n->next = (SymNumber *)tls_ecec;
    tls_ecec = n;
}
