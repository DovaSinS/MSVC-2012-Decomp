// Switching on a 64-bit value: when the pattern is worth rewriting.
#include "fleet/tuple_s012.h"

struct casenode_st {
    casenode_st *next;
    int field_4;
    __int64 value1;
    __int64 value2;
    int field_18[11];
    unsigned char flags;
};

struct SzoOpnd {
    int field_0, field_4;
    unsigned char byte_8;
};

// @ 0x101e4be0 open frame: a volatile local reproduces the frame but adds a read; without it there is no frame
int __fastcall SzoWantInt64Switch(casenode_st *node, Tuple *t)
{
    volatile int frame;
    (void)frame;
    if (t->opcode != 0x510)
        return 0;
    Tuple *dst = t->dst;
    int mask = 1 << dst->kind;
    mask &= 6;
    if (!mask)
        return 0;
    if (((SzoOpnd *)dst->field_24)->byte_8 != 3)
        return 0;
    if ((unsigned short)(t->type.bits & 0xfff) != 8)
        return 0;

    unsigned count = 0;
    casenode_st *cur = node;
    if (!cur)
        return 0;
    while (cur) {
        if (cur->flags & 1)
            break;
        if (cur->value1 < cur->value2)
            count += 2;
        else
            break;
        cur = cur->next;
    }
    if (count < 4)
        return 0;

    int sign_ext = ((dst->type.bits & 0x1f000) == 0x1000);
    for (casenode_st *p = node; p; p = p->next) {
        if (sign_ext) {
            if (p->value1 != (__int64)(int)p->value1) return 0;
            if (p->value2 != (__int64)(int)p->value2) return 0;
        } else {
            if (p->value1 != (unsigned __int64)(unsigned int)p->value1) return 0;
            if (p->value2 != (unsigned __int64)(unsigned int)p->value2) return 0;
        }
    }
    return 1;
}
