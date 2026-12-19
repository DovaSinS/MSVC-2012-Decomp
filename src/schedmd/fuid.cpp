// Which functional unit an instruction's opcode belongs to.
#include "tuple.h"

struct OpInfo {
    int field_0;
    int field_4;
    int field_8;
};

extern __declspec(thread) void *tls_11cb4;   // the OpInfo table
extern __declspec(thread) short tls_11c48;   // the current unit
extern int tls_index;
extern int g_10016338[];                     // 5-word unit masks, one group per unit

extern __declspec(thread) char tls_8[];

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tls_11cb4) &State_11cb4()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_11cb4) *)(state + 0x11cac);
}

// @ 0x100e47b0 open 55% other: the original repeats the opcode bound check with the limit kept in eax, loads the OpInfo table through base+8+0x11cac, and saves the TLS base in edi; this compiler folds the limit and loads the table directly. The five-way mask search itself matches apart from the loop counter's register.
int __fastcall SchmdInstrFuncUnitID(Tuple *t)
{
    unsigned opcode = t->opcode;
    unsigned limit = 0x4f5;
    if (!opcode || opcode >= limit)
        return 0;
    int bits = ((OpInfo *)State_11cb4())[opcode].field_8;
    int *p = g_10016338 + (int)tls_11c48 * 5;
    for (int i = 0; i < 5; ++i) {
        if (*p & bits)
            return i;
        ++p;
    }
    return 0;
}
