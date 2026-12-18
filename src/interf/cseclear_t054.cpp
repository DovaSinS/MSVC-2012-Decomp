// interf.obj: clear the value info recorded for a symbol in CSE tables.
#include "internal.h"

extern __declspec(thread) int tls_index;
struct SymNode { SymNode *field_0; tagSYM *sym; };
extern __declspec(thread) SymNode *tls_ecb8;

int ItfSymsPartialInterf(tagSYM *a, tagSYM *b);
int ItfIsMemberOfPas(tagSYM *sym, unsigned pas);
int ItfCSETypeIsKilled(tagSYM *sym, unsigned type);

// @ 0x100e4f90 open other: needs the compiler's register choices around the symbol chains and the two interface tests
void __fastcall ItfCSEClearSymValueInfo(tagSYM *sym, Tuple *tuple, unsigned type)
{
    SymNode *node = tls_ecb8;
    if (!node)
        return;
    tagSYM *s = node->sym;
    if (s->byte_8 == 3)
        node = (SymNode *)node->field_0;
    else if (s->field_38) {
        if (sym && ItfSymsPartialInterf(sym, s))
            return;
    }
    if (tuple) {
        if (ItfIsMemberOfPas(s, *(unsigned *)((char *)tuple + 0x28))) {
            if (!type)
                s->field_38 = 0;
            else if (ItfCSETypeIsKilled(s, type))
                return;
        }
    }
}
