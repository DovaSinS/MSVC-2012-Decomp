// Whether a range of instructions is worth scheduling.
#include "tuple.h"

extern __declspec(thread) int tls_11450;
int __fastcall SchmdBlockNeedPreSchedule(Tuple *first, Tuple *last);

// @ 0x10192d50 open layout: same code, but the original puts the SchmdBlockNeedPreSchedule call in a cold block after the loop, tests the loop at the top, and keeps two epilogues (93 bytes against our 91)
int __fastcall SchNeedSchedule(Tuple *first, Tuple *last)
{
    int n = 0;
    if (tls_11450 != 0 && !SchmdBlockNeedPreSchedule(first, last))
        return 1;
    if (first->opcode == 0x597)
        return 1;
    for (Tuple *t = first; t != last; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (++n >= 2)
                return 0;
        }
    }
    return 1;
}
