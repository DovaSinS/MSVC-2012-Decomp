#include "lur.h"

struct Holder18 { char pad[0x18]; Tuple *field_18; };
struct Node34 {
    char pad[4];
    int field_4;                                   // 0x4
    char pad2[0x28];
    Tuple *field_30;                               // 0x30
    Tuple *field_34;                               // 0x34
};

extern "C" unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flags);
int __fastcall LurInvariantTree(tagLOOP *loop, Tuple *t, int depth);
int __fastcall LurInvariantLeaf(tagLOOP *loop, Tuple *t, int depth);

// @ 0x100871f0 open other: the original keeps the loop in edi and walks the sibling chain with esi, testing the head
// before the loop; the build keeps the loop in a different register and starts the loop at the first sibling, so the
// side-effect call and the recursive call fall in different basic blocks.
int __fastcall LurInvariantTree(tagLOOP *loop, Tuple *t, int depth)
{
    Holder18 *h = (Holder18 *)t->field_24;
    Node34 *n = (Node34 *)h->field_18;
    if (n->field_4 != 0)
        return 0;
    if (QuerySideEffectHelper((Tuple *)n, 1))
        return 0;
    if (!n->field_30)
        return 1;
    for (Tuple *s = n->field_30; s; s = s->next) {
        int kind = s->kind;
        unsigned int bit = 1u << kind;
        if (bit & 0x60) {
            if (!(bit & 0x180) && depth == 0) {
                if (!LurInvariantLeaf(loop, s, 0))
                    return 0;
                return 1;
            }
            if (bit & 0x180)
                return 1;
        } else if (kind == 2) {
            if (*(int *)((char *)s + 0x1c) & 0x2100)
                return 0;
        } else if (kind == 6) {
            return 0;
        }
        if (bit & 6) {
            Holder18 *sh = (Holder18 *)s->field_24;
            if (sh && *(int *)((char *)sh->field_18 + 0x18) != 0) {
                if (!LurInvariantTree(loop, s, depth))
                    return 0;
            }
        }
    }
    return 1;
}
