// Lowering a unary instruction's operand and converting the operation.
#include "tuple.h"

struct tagFUNC;
void __fastcall WvmLoOperand(tagFUNC *func, Tuple *t);
void __fastcall WvmLoConvert(Tuple *t, unsigned char flag);
void __fastcall WvmLoOvConvert(Tuple *t);
Tuple *__fastcall WvmMakeInstr(unsigned long opcode, TupleType type);

// @ 0x100ebb50 open schedule: the original keeps a home slot for ECX and a full call to WvmLoConvert; ours tail-calls and places the cold block first
void __fastcall WvmLoUnary(tagFUNC *func, Tuple *t)
{
    Tuple *src = t->src;
    TupleType type = t->type;
    WvmLoOperand(func, src);
    switch (t->opcode) {
    case 0x50f:
    case 0x514:
        WvmLoConvert(t, 0);
        break;
    case 0x515:
        WvmLoOvConvert(t);
        break;
    case 0x516:
        WvmMakeInstr(0x668, type);
        break;
    case 0x51d:
        WvmMakeInstr(0x667, type);
        break;
    }
    volatile Tuple *after = t;
    (void)after;
}
