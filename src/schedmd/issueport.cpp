// Target-specific scheduling: the issue port of a dependence-graph node.
#include "tuple.h"

struct tagDAGNODE {
    int field_0;
    int field_4;
    void *successors;
    void *predecessors;
    tagDAGNODE *field_10;
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;                    // 0x1c
};

// The table pointer lives at thread offset 8 + 0x11cac, i.e. 0x11cb4; the original reaches it by adding 8 to the
// thread block first.
struct TlsRest {
    char pad[0x11cac];
    void *opInfo;
};
extern __declspec(thread) char tls_8[8];
extern int tls_index;

struct OpInfo {
    int field_0;
    int field_4;
    int field_8;                    // the issue-port description
};

static __forceinline void *restTable()
{
    TlsRest *rest = (TlsRest *)((char *)tls_8 + 8);
    return rest->opInfo;
}

int __fastcall SchmdPortCallbacks(Tuple *atom);
int __fastcall SchmdHasMemoryAccesses(Tuple *atom, int a, int b);

// @ 0x10253ab0 open regalloc: the original keeps the opcode in edi and the port in esi, and reaches the table with an explicit add eax,8 before [eax+0x11cac]; ours swaps those two registers and lets the linker fold the 8 into the TLS relocation. The callback path also shares the original's epilogue rather than being a tail call.
int __fastcall SchmdDagIssuePort(tagDAGNODE *node)
{
    Tuple *atom = node->atom;
    if (!atom)
        return 0x30;
    unsigned opcode = (unsigned)atom->opcode;
    int zero = 0;
    int desc = opcode < 0x4f5 ? ((OpInfo *)restTable())[opcode].field_8 : zero;
    if (!desc)
        return 0x30;
    int descAgain = opcode < 0x4f5 ? ((OpInfo *)restTable())[opcode].field_8 : zero;
    if (descAgain & 0x20000)
        return SchmdPortCallbacks(atom);
    if (SchmdHasMemoryAccesses(atom, 0, 1)) {
        int d = opcode < 0x4f5 ? ((OpInfo *)restTable())[opcode].field_8 : zero;
        if (d & 0xf000) {
            int d2 = opcode < 0x4f5 ? ((OpInfo *)restTable())[opcode].field_8 : zero;
            return d2 >> 8;
        }
    }
    int d3 = opcode < 0x4f5 ? ((OpInfo *)restTable())[opcode].field_8 : zero;
    return d3 & 0xf0;
}
