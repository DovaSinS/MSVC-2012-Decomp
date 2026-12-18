// Destination lowering in lowerw.obj. Uses the copy-constructing TupleType of tuple.h so that a
// TupleType passed by value is placed on the stack, as in the original.
#include "tuple.h"

void __fastcall WvmLoStoreSym(Tuple *t);
unsigned char __fastcall WvmLoIndirAddr(tagFUNC *func, Tuple *t, int flag);
Tuple *__fastcall WvmMakeIndirLoadStore(TupleType type, unsigned char opcode, int flag, int zero);

// @ 0x100eb220 open regalloc: original spills func with push ecx and keeps t in ESI/opcode in BL; build tail-calls WvmLoStoreSym with t in EDI.
void __fastcall WvmLoDst(tagFUNC *func, Tuple *t)
{
    unsigned char opcode;
    switch (t->kind) {
    case 2:
        WvmLoStoreSym(t);
        break;
    default:
        opcode = WvmLoIndirAddr(func, t, 1);
        TupleType type = t->type;
        WvmMakeIndirLoadStore(type, opcode, ((unsigned)t->block >> 8) & 1, 0);
        break;
    }
}
