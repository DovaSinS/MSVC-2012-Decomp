#include <stddef.h>

class Tuple {
public:
    void *vtable;                   // 0
    Tuple *next;                    // 4
    unsigned opcode;                // 8
    volatile unsigned char kind;    // 0xc
    unsigned char flags;            // 0xd
    char pad[2];
    unsigned type;                  // 0x10
    char pad2[0x14];
    void *reg;                      // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

// @ 0x10081c60 open layout: the profiled build moves the leaf-kind switches into cold blocks; ours keeps them inline
int __fastcall PpSsaIsTailMergeCand(Tuple *a, Tuple *b)
{
    if (a->opcode != b->opcode)
        return 0;
    Tuple *as = a->src;
    Tuple *bs = b->src;
    if (!bs) {
        Tuple *an = a->next;
        Tuple *bn = b->next;
        if (!an || !bn)
            return 0;
        if (!(an->flags & 1) || !(bn->flags & 1))
            return 0;
        return an->opcode == bn->opcode;
    }
    if (!as)
        return 0;
    if (as->kind == 1 && bs->kind == 1 && as->reg && bs->reg &&
        *(unsigned *)((char *)as->reg + 0xc) == *(unsigned *)((char *)bs->reg + 0xc)) {
        as = as->next;
        while (as) {
            if (as->kind == 7) {
                Tuple *an = as->next;
                Tuple *bn = bs->next;
                if (an && bn && an->reg == bn->reg)
                    return 1;
                return 0;
            }
            if (as->kind == 2) {
                if (bs->kind != 2)
                    return 0;
                Tuple *av = (Tuple *)as->reg;
                Tuple *bv = (Tuple *)bs->reg;
                if (av && bv && *(unsigned *)((char *)av + 0xc) == *(unsigned *)((char *)bv + 0xc))
                    return 1;
                return 0;
            }
            return 0;
        }
    }
    return 0;
}
