// Moving block-end tuples into the SDU tree while walking a tuple chain.
#include "fleet/tuple_s012.h"

extern Tuple *__fastcall SduTreeRoot(Tuple *t);

struct TlsState {
    char pad_0[0xddf4];
    int field_ddf4;
};
extern __declspec(thread) TlsState tls_0;

// @ 0x100b8a10 open regalloc: the original keeps the tree root in esi and the walk cursor in ebx; the build swaps them
void __fastcall MoveBlkends(Tuple *t, Tuple *list, tagFUNC *func)
{
    (void)func;
    char *base = (char *)&tls_0;
    base += 8;
    if (*(int *)(base + 0xdcec)) {
        Tuple *root = SduTreeRoot(list);
        Tuple *p = t;
        while (p->opcode != 0x593) {
            Tuple *next = p->next;
            if (p->opcode == 0x599) {
                Tuple::Unlink(p);
                p->next = root->next;
                root->next = p;
                p->prev = root;
                p->next->prev = p;
                root = p;
            }
            p = next;
        }
    }
}
