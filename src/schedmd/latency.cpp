// Target-specific scheduling: a dependence-graph node's latency.
#include "tuple.h"
#include "symtab.h"

struct tagDAGNODE;
struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
    tagDAGNODE *field_c;
    int field_10;
    unsigned short stallCount;
    unsigned short field_16;
};
struct tagDAGNODE {
    int field_0;
    int field_4;
    tagDAGEDGE *successors;
    tagDAGEDGE *predecessors;
    tagDAGNODE *field_10;
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;
    int field_20;
    unsigned short count_a;
    unsigned short field_26;
    unsigned short count_b;
    unsigned short field_2a;
    int heuristic;
    int priority;
    int position;
    int field_38;
    unsigned char field_3c;
    unsigned char field_3d;
    unsigned short func_unit;
};

int SchmdLatencyCallbacks(Tuple *atom);

struct OpInfo {
    int field_0;
    int field_4;
    int field_8;
};
extern __declspec(thread) void *tls_11cb4;
extern int tls_index;

static __forceinline bool NeedsLatency(unsigned char kind)
{
    return kind == 6 || ((1 << kind) & 0x18) != 0 || kind == 2;
}

// Does the atom read or write a register that makes it touch memory for latency purposes?
static __forceinline int OperandCount(Tuple *atom)
{
    int mem = 1;
    Tuple *p = atom->dst;
    while (p) {
        if (NeedsLatency(p->kind))
            return mem;
        p = p->next;
    }
    p = atom->src;
    while (p) {
        if (NeedsLatency(p->kind))
            return mem;
        p = p->next;
    }
    return mem - 1;
}

// @ 0x100e4820 forced 0,2,7,3,4,5,6,8,13,9,10,11,12,14,15,16,18,19,28,29,20,21,23,24,25,26,27,17,22,1
int __fastcall SchmdDagLatency(tagDAGNODE *node)
{
    Tuple *atom = node->atom;
    if (!atom)
        return 0;
    int mem = OperandCount(atom);
    unsigned opcode = (unsigned)atom->opcode;
    int extra = 0;
    int desc = opcode < 0x4f5 ? ((OpInfo *)tls_11cb4)[opcode].field_0 : extra;
    if (desc & 0x10000)
        return SchmdLatencyCallbacks(atom) + 1;
    int descAgain = opcode < 0x4f5 ? ((OpInfo *)tls_11cb4)[opcode].field_0 : extra;
    if (mem)
        extra = (char)((opcode < 0x4f5 ? ((OpInfo *)tls_11cb4)[opcode].field_0 : extra) >> 8);
    return (char)descAgain + 1 + extra;
}
