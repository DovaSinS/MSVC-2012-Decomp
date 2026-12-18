// Target-specific scheduling: the issue port of a tuple on the Atom and K8 targets.
#include "tuple.h"

int __fastcall SchmdHasMemoryAccesses(Tuple *t, int, int);

// @ 0x10253cd0 open regalloc: the original keeps t->src in ecx and reloads t->src->next in the default block, and shares the kind==1 return block between that block and the memory-access path; ours keeps the source in eax/edx and duplicates the return block. The 16-bit type-test block already matches byte for byte.
int __fastcall SchmdPortCallbacks(Tuple *t)
{
    unsigned opcode = (unsigned)t->opcode;
    if (opcode == 0x12) {
        if (SchmdHasMemoryAccesses(t, 0, 1))
            return t->src->next->kind == KIND_REG ? 0x30 : 0x40;
        return 0x20;
    }
    if (opcode <= 0xf6) {
        unsigned short tp = (unsigned short)t->type.bits;
        if ((tp & 0xfff) == 4)
            return 0x10;
        return 0x30;
    }
    if (opcode == 0x103) {
        if (SchmdHasMemoryAccesses(t, 0, 1))
            return t->src->next->kind == KIND_REG ? 0x30 : 0x40;
        return 0x20;
    }
    if (opcode == 0x1e2 || opcode <= 0x1e8 || opcode <= 0x1eb) {
        Tuple *n = t->src->next;
        unsigned char k = n->kind;
        if (k == 7 || k == 4 || (k == 3 && n->opcode != 0x4fc))
            return 0x20;
        if (k == 3)
            return n->kind == KIND_REG ? 0x30 : 0x40;
        if (t->src->kind == 4 || t->src->kind == 1)
            return 0x20;
        if (k == 5 && (n->opcode == 0x502 || n->opcode == 0x503))
            return 0x20;
        return 0x30;
    }
    if (t->src->next->kind == 7 && t->src->next->field_28 == 1 && t->src->next->field_2c == 0)
        return 0x10;
    return t->src->next->kind == KIND_REG ? 0x30 : 0x40;
}
