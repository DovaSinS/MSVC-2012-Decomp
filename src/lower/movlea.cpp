// Choose the opcode of the move (or lea) that realises a tuple operand.
#include "globopt.h"

extern int tls_index;
extern int FWvmSafe;
extern unsigned Vex_Opcodes[];
extern __declspec(thread) int tls_dcf4;

unsigned long __fastcall LoMoveOpcode(TupleType type, unsigned long size);
unsigned long __fastcall LoUnalignedMoveOpcode(TupleType type);

// A slice of the thread's state that this function reads through its nested pool pointers.
struct MovThreadState {
    unsigned char pad0[8];
    void *field_8;
    unsigned char pad1[0x364 - 0xc];
    unsigned char field_364;
    unsigned char pad2[0x848 - 0x365];
    void *field_848;
    unsigned char pad3[0xdcf4 - 0x850];
    int field_dcf4;
};
extern __declspec(thread) MovThreadState tls_movstate;

// The instruction chosen for each operand whose base type is one of the small integer/pointer classes.
static unsigned long __fastcall opcodeForBaseType(Tuple *t, unsigned base)
{
    TupleType ty = t->type;
    unsigned sub = ty.bits & 0xfff;
    switch (base) {
    case 7:  // pointer
        if ((sub & 0xfff) == 4)  return 0x13b;
        return 0x13b;
    case 8:  // 8-byte integer
        if ((sub & 0xfff) == 0x10) return 0x142;
        return 0x13e;
    case 9:  // word
        if ((sub & 0xfff) == 0x10) return 0x13c;
        return 0x13d;
    case 10: // dword
        if ((sub & 0xfff) == 0x10) return 0x13e;
        if ((sub & 0xfff) == 8)    return 0x154;
        if ((sub & 0xfff) == 4)    return 0x159;
        return 0x151;
    default:
        return 0x13b;
    }
}

// @ 0x10146e50 open layout: profiled; the base-type dispatch and the VEX/alignment cases were moved cold.
unsigned long __fastcall LoMOVorLEA(Tuple *t)
{
    unsigned char k = t->kind;
    TupleType ty = t->type;

    if (k == 3) {
        Tuple *src = *(Tuple **)((char *)t + 0x24);
        if (!src)
            return 0x13b;
        unsigned char how = *(unsigned char *)((char *)src + 0x30);
        if (!how)
            return 0x114;
        unsigned long size = 1ul << (how ? (how - 1) : 0);
        unsigned long sub = ty.bits & 0xfff;
        if (size < sub)
            return LoMoveOpcode(ty, size);
        return 0x13b;
    }

    if (k == 6) {
        Tuple *src = *(Tuple **)((char *)t + 0x24);
        unsigned char sk = src ? *(unsigned char *)((char *)src + 8) : 0;
        if (sk == 4 || sk == 5 || sk == 3 || sk == 6)
            return 0x114;
        return opcodeForBaseType(t, (ty.bits >> 12) & 0x1f);
    }

    if (k == 5) {
        if (!FWvmSafe) {
            unsigned char k2 = *(unsigned char *)((char *)t + 0x3c);
            if (k2 == 7 || k2 == 4)
                return 0x13b;
            if (k2 == 3)
                return opcodeForBaseType(t, (ty.bits >> 12) & 0x1f);
            if (k2 == 5 && t->opcode != 0x502 && t->opcode != 0x503)
                return 0x114;
        }
        return LoUnalignedMoveOpcode(ty);
    }

    if (k == 2) {
        if (tls_movstate.field_dcf4)
            return LoUnalignedMoveOpcode(ty);
        return 0x13b;
    }

    unsigned base = (ty.bits >> 12) & 0x1f;
    if (base == 5)
        return opcodeForBaseType(t, 10);
    if (base == 7)
        return opcodeForBaseType(t, 8);
    if (base == 8)
        return opcodeForBaseType(t, 9);
    if (base == 9)
        return opcodeForBaseType(t, 10);

    if ((ty.bits & 0xfff) == 4)
        return 0x13e;
    return 0x13b;
}
