#include <stddef.h>

// A register operand's SSA record.
struct SsaRegister {
    char field_0[8];
    unsigned char opcode;           // +8
    char field_9[3];
    char field_c[0x14];
    unsigned number;                // +0x20
};

struct MdBarrier {
    char field_0[0x58];
    void *def_number;               // +0x58
};

extern __declspec(thread) MdBarrier *tls_dccc;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    char field_d[0x1b];
    SsaRegister *reg;               // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

// @ 0x101a4460 open layout: the profiled build moves the final compare into a cold block with a reloaded reg and branch; ours folds it to setne
int __fastcall PpSsaMdCanDelete(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst || dst->kind != 1)
        return 1;
    SsaRegister *reg = dst->reg;
    if (!reg || reg->opcode != 1)
        return 1;
    void *q = tls_dccc->def_number;
    if (!q)
        return 1;
    if (reg->number == (unsigned)q)
        return 0;
    return 1;
}
