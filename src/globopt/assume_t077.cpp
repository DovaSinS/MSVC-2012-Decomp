// Checking an assertion expression: look for an assume symbol in the source chain.
#include "tuple.h"

// The symbol fields this test reads (field_8 is a byte here, as in the original build).
struct tagAssumeSym {
    char pad_0[8];
    unsigned char field_8;
    char pad_9[0xf];
    void *field_18;
};

// @ 0x101aa950 open regalloc: the original keeps 1 out of a register (mov dl,1 / xor eax;inc eax) and keeps the top-tested loop; ours CSEs it into ebx and rotates the loop
unsigned char __fastcall GoptCheckAssumeExpr(Tuple *t, int, int *result)
{
    if (!Tuple::QuerySideEffectHelper(t, 1)) {
        for (Tuple *s = t->src; s; s = s->next) {
            if (((1 << s->kind) & 6) != 0) {
                tagAssumeSym *sym = (tagAssumeSym *)s->sym;
                if (sym->field_8 == 3 && sym->field_18 == 0) {
                    *result = 0;
                    return 1;
                }
                *result = 1;
                return 0;
            }
        }
        *result = 1;
        return 0;
    }
    *result = 0;
    return 1;
}
