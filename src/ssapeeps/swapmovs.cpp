#include <stddef.h>

struct tagSYMBOL {
    char pad[0x20];
    unsigned number;                 // +0x20
};

struct tagSYM {
    char pad[8];
    unsigned char opcode;            // +8
    char pad2[3];
    tagSYMBOL *sym;                  // +0xc
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    volatile unsigned char kind;     // 0x0c
    char pad[3];
    unsigned type;                   // 0x10
    char pad2[0x14];
    tagSYM *reg;                     // 0x28
    char pad3[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34

    static Tuple *__fastcall FindNextInstrBB(Tuple *t);
    static void __fastcall MoveBefore(Tuple *t, Tuple *before);
};

static int is_reg_operand(Tuple *t)
{
    return t && t->kind == 1 && t->reg && t->reg->opcode == 1;
}

// @ 0x10076110 open layout: the profiled build moves the two opcode cases into cold blocks; ours evaluates them in line
int __fastcall PpSsaSwapMovs(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!is_reg_operand(dst))
        return 0;
    Tuple *src = t->src;
    if (!src || src->kind != 7)
        return 0;
    unsigned ty = (unsigned short)t->type & 0xfff;
    if (ty < 4)
        return 0;
    unsigned num = dst->reg->sym->number;
    if (num < 9 || num > 0x10)
        return 0;
    Tuple *next = Tuple::FindNextInstrBB(t);
    if (!next)
        return 0;
    if (next->opcode == 0x13b) {
        Tuple *ns = next->src;
        if (!ns || ns->kind != 7)
            return 0;
        unsigned nty = (unsigned short)next->type & 0xfff;
        if (nty < 4)
            return 0;
        if (!is_reg_operand(next->dst))
            return 0;
        unsigned nnum = next->dst->reg->sym->number;
        if (nnum < 9)
            return 0;
        if (nnum <= 0x10)
            return 0;
        Tuple::MoveBefore(t, next);
        return 1;
    }
    if (next->opcode != 0x2b5)
        return 0;
    Tuple *ns = next->src;
    if (!is_reg_operand(ns))
        return 0;
    if (!is_reg_operand(ns->next))
        return 0;
    unsigned a = ns->reg->sym->number;
    unsigned b = ns->next->reg->sym->number;
    if (a != b)
        return 0;
    Tuple::MoveBefore(t, next);
    return 1;
}
