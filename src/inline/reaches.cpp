// Whether an inline assembly region reaches the exit.
#include "fleet/tuple_s012.h"

extern __declspec(thread) int tls_1073c;

// @ 0x101c9aa0 open other: duplicate loop test and TLS displacement differ from the original
int __fastcall AsmReachesExit(Tuple *start)
{
    for (Tuple *t = start->next; t != start; t = t->next) {
        if (t->kind == 0x18)
            return 1;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x547) {
            Tuple *a = *(Tuple **)((char *)t->src + 0x24);
            t = *(Tuple **)((char *)a + 0x37);
            continue;
        }
        if (t->kind != 0x14 || t->opcode != 0x58f || tls_1073c != 2)
            return 0;
    }
    return 0;
}
