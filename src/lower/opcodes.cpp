// Lowering: picking the instruction opcode for a move.
#include "tuple.h"

extern unsigned long Vex_Opcodes[];
extern __declspec(thread) unsigned char tls_0[0x12000];

// The compiler options live behind the pointer in the TLS block at offset 0x850.
struct VexFlags { char pad[0x364]; unsigned char flags; };
struct TlsVex { char pad[0x848]; VexFlags *flags; };

static unsigned long map_vex(unsigned long op)
{
    TlsVex *t = (TlsVex *)((char *)tls_0 + 8);
    if (t->flags->flags)
        return Vex_Opcodes[op];
    return op;
}

// @ 0x10147070 open regalloc: the original keeps the base type in ecx, the operand in eax and the mapped opcode in edx, sharing one vex check at the end; this build keeps the mapped opcode in eax and duplicates the check per case
unsigned long __fastcall LoMoveOpcode(TupleType type)
{
    unsigned long t = type.bits;
    unsigned long op;
    switch (t >> 12 & 0x1f) {
    default:
        return 0x13b;
    case 5:
        op = (t & 0xfff) == 4 ? 0x159 : 0x154;
        break;
    case 12:
        if ((t & 0xfff) == 0x10)
            op = 0x13d;
        else if ((t & 0xfff) == 8)
            op = 0x154;
        else
            return 0x326;
        break;
    case 13:
        if ((t & 0xfff) == 0x10)
            op = 0x13c;
        else if ((t & 0xfff) == 4)
            op = 0x159;
        else if ((t & 0xfff) == 8)
            op = 0x151;
        else
            return 0x32a;
        break;
    case 14:
        if ((t & 0xfff) == 0x10)
            op = 0x142;
        else if ((t & 0xfff) == 4)
            op = 0x13e;
        else if ((t & 0xfff) == 8)
            op = 0x154;
        else
            return 0x327;
        break;
    case 15:
        return (t & 0xfff) == 4 ? 0x13e : 0x151;
    }
    return map_vex(op);
}

// @ 0x10153950 open regalloc: the original uses edx for the opcode and folds the comparisons into 16-bit tests, with part of the switch in the cold area; this build uses eax and a different block order
unsigned long __fastcall LoUnalignedMoveOpcode(TupleType type)
{
    unsigned long t = type.bits;
    unsigned long op;
    switch (t >> 12 & 0x1f) {
    default:
        return 0x13b;
    case 5:
        return map_vex((t & 0xfff) == 4 ? 0x159 : 0x154);
    case 12:
        if ((t & 0xfff) == 0x20)
            return Vex_Opcodes[0x13d];
        if ((t & 0xfff) == 4)
            return 0x159;
        return (t & 0xfff) == 8 ? map_vex(0x154) : 0x345;
    case 13:
        if ((t & 0xfff) == 0x10)
            return map_vex(0x142);
        if ((t & 0xfff) == 0x20)
            return 0x32b;
        return (t & 0xfff) == 8 ? map_vex(0x154) : 0x344;
    case 14:
        return (t & 0xfff) == 0x10 ? 0x15e : 0x154;
    case 15:
        return (t & 0xfff) == 8 ? map_vex(0x154) : 0x345;
    }
}
