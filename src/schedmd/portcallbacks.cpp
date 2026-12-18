// Target-specific scheduling: the issue ports an instruction can go to, as a mask.
#include "tuple.h"

enum {
    KIND_INDIR = 4,
    KIND_INT_CONST = 7,
    PORT_0 = 0x10,
    PORT_1 = 0x20,
    PORT_0_OR_1 = 0x30,
    PORT_2 = 0x40,
};

int SchmdHasMemoryAccesses(Tuple *atom, int src, int dst);

// The ports of the opcodes whose answer depends on the operands. The cases are the opcodes whose entry in
// the opcode table at 0x10023ac0 has bit 0x20000 at +8: SchmdDagIssuePort calls this for no other.
// @ 0x10253cd0 exact
int SchmdPortCallbacks(Tuple *atom)
{
    switch ((unsigned)atom->opcode) {
    case 0x12:
        if (!SchmdHasMemoryAccesses(atom, 0, 1))
            return PORT_1;
        return atom->src->next->kind == KIND_REG ? PORT_0_OR_1 : PORT_2;

    case 0x200: {
        // Spelled for the bytes: with the kind tested again in the read of the value, the compiler keeps it in al, and
        // the volatile read of `next` is what makes it load the operand a second time, as the original does.
        unsigned char kind = atom->src->next->kind;
        if (kind == KIND_INT_CONST
            && (kind == KIND_INT_CONST ? *(__int64 *)&(*(Tuple *volatile *)&atom->src->next)->field_28 : 0) == 1)
            return PORT_0;
        return PORT_0_OR_1;
    }

    case 0x1e2:
    case 0x1e4:
    case 0x1e5:
    case 0x1e6:
    case 0x1e7:
    case 0x1e8:
    case 0x1ea:
    case 0x1eb: {
        Tuple *count = atom->src->next;
        if (count->kind == KIND_INT_CONST || count->kind == KIND_INDIR || (count->kind == 3 && count->opcode != 0x4fc)
            || (count->kind == 5 && (count->opcode == 0x502 || count->opcode == 0x503)))
            return PORT_0;
        return PORT_0_OR_1;
    }

    case 0x103:
        if (atom->src->kind == KIND_INDIR || atom->src->kind == KIND_REG)
            return PORT_1;
        return PORT_0_OR_1;

    case 0xf5:
    case 0xf6:
        if (((unsigned short)atom->type.bits & 0xfff) == 4)
            return PORT_0;
        return PORT_0_OR_1;

    default:
        __assume(0);
    }
}
