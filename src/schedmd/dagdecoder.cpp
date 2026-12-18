// Classify a DAG node's atom for the K8 decoder: the opcode's port flags, adjusted by whether either operand
// chain contains a memory reference. Opcode 0x4f5 and above are handed to the callback decoder instead.
#include "tuple.h"

struct tagDAGNODE {
    char field_0[0x1c];
    Tuple *atom;                    // 0x1c
};
struct OpInfo {
    int field_0;
    int field_4;
    int field_8;
};

extern int tls_index;
extern __declspec(thread) OpInfo tls_11cb4[0x4f5];

int SchmdDecoderCallbacks(Tuple *atom);

static int hasMemory(Tuple *e)
{
    for (; e; e = e->next) {
        unsigned char kind = e->kind;
        if (kind == 6 || ((1u << kind) & 0x18) || kind == 2)
            return 1;
    }
    return 0;
}

// @ 0x100e5d80 open other: the original walks both operand chains inline and computes the final index with a neg/sbb/and shift from the two memory flags; this source expresses both walks as one helper, so the register assignment and the branch shape of the tail differ.
int __fastcall SchmdDagDecoder(tagDAGNODE *node)
{
    Tuple *atom = node->atom;
    if (!atom)
        return 0;
    unsigned opcode = atom->opcode;
    if (!opcode || opcode >= 0x4f5)
        return 0;
    int flags = tls_11cb4[opcode].field_4;
    if (flags & 0x40)
        return 2;
    int srcMem = hasMemory(atom->src);
    int dstMem = hasMemory(atom->dst);
    int shift = srcMem ? 0 : 4;
    if (dstMem)
        shift = 2;
    return (flags >> shift) & 3;
}
