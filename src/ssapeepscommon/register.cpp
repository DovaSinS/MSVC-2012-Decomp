#include "ssa.h"

extern const unsigned long RegAttrib[];

// Decide whether the tuple t may have its destination register replaced by
// the register of the tuple reg.  Most opcodes are unconditionally allowed;
// the groups around 0x15b and 0xf5 need the two sources to share a register.
// @ 0x100756b0 open layout: the original splits the opcode range checks and the 0x13b/0xf5 operand comparisons into cold blocks; the build keeps one hot chain
int __fastcall PpSsaCanReplaceByAnotherRegister(Tuple *t, Tuple *reg)
{
    if (*(unsigned char *)((char *)reg + 0x1c) & 0x80)
        return 0;
    unsigned op = t->opcode;
    if (op > 0x15d) {
        if (op > 0x16d) {
            if (op != 0x21b && op != 0x29e && op != 0x283)
                return 0;
            return 1;
        }
        if (op >= 0x160) {
            if (op == 0x160 || op == 0x163)
                return 0;
            if (op == 0x161 || op == 0x162)
                return 1;
            return 0;
        }
        return 0;
    }
    if (op >= 0x15b)
        return 0;
    if (op > 0x76) {
        if (op > 0xf6)
            return 0;
        if (op == 0xf5) {
            Tuple *s = t->src;
            if (s->kind != 1 || !s->reg || s->reg->kind != 1)
                return 0;
            Tuple *n = s->next;
            if (n->kind != 1 || !n->reg || n->reg->kind != 1)
                return 0;
            if (s->reg->number == n->reg->number)
                return 0;
            return reg == n;
        }
        if (op == 0xf2 || op == 0xf3 || op == 0xf4)
            return 1;
        if (op == 0x31 || op == 0x32)
            return op == 0x32;
        return 0;
    }
    if (op == 0x76)
        return 1;
    if (op >= 2 && op <= 3)
        return 1;
    if (op == 0xa)
        return 1;
    if (op <= 0x21) {
        if (op == 0x13b) {
            Tuple *d = t->dst;
            if (d->kind == 6)
                return 0;
            Tuple *s = t->src;
            return s->kind != 6;
        }
        return 0;
    }
    return 0;
}
