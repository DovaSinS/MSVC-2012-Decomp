// Deleting tuples from a function after global optimisation.
#include "tuple.h"

struct DeleteList {
    char pad_0[0x20];
    Tuple *last;                               // +0x20
};
struct DeleteFirst {
    char pad_0[0x1c];
    Tuple *first;                              // +0x1c
};
struct DeleteBlock {
    DeleteFirst *firstBlock;                   // +0
    DeleteList *list;                          // +4
};
struct tagFUNC {
    char pad_0[8];
    DeleteBlock *block;                        // +8
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_ed08;
extern __declspec(thread) int tls_1073c;       // Pogo state

void __fastcall Remove(Tuple *t);
void __fastcall RemoveSwitch(Tuple *t);
void __fastcall RemoveLabel(Tuple *t);
void __fastcall RemoveBranch(Tuple *t);
void __fastcall PogoTupCondToUncondBranch(Tuple *t);

// @ 0x1007c520 open layout: the profile moves the kind-dispatched Remove calls into the cold area, and the compiler keeps the loop condition and the field_24 test apart
void __fastcall LgoDelete(tagFUNC *func)
{
    DeleteBlock *b = func->block;
    Tuple *last = b->list->last;
    Tuple *t = b->firstBlock->first;
    if (t == last)
        return;
    (void)tls_index;
    while (t != last) {
        Tuple *next = t->next;
        if (t->field_24) {
            unsigned mask = 1u << t->kind;
            if ((mask & 0xa0000) != 0 || t->kind == 14) {
                tls_ed08 = 1;
            } else if (t->kind == 17) {
                if (tls_1073c)
                    PogoTupCondToUncondBranch(t);
                RemoveBranch(t);
            } else if (t->kind == 19) {
                RemoveSwitch(t);
            } else if (t->kind == 26) {
                RemoveLabel(t);
            } else {
                Remove(t);
            }
        }
        t = next;
    }
}
