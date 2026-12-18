// Adding a tuple's uses to a block's work list.
#include "tuple.h"

struct tagBlkInfo {
    char pad_0[0x10];
    struct Node *field_10;
};
struct Node {
    Node *field_0;
    Tuple *field_4;
};

extern __declspec(thread) Node *tls_ed28;
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x101adf30 forced 0,2,3,1
void __fastcall LgoAddTuples(tagBlkInfo *info, Tuple *t)
{
    Node *node;
    if (tls_ed28) {
        node = tls_ed28;
        tls_ed28 = node->field_0;
    } else {
        node = (Node *)getmem(8, 8);
    }
    node->field_4 = t;
    node->field_0 = info->field_10;
    info->field_10 = node;
}
