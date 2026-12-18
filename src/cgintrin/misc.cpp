// More intrinsic expansions: control-register access, segment limits, and masks.
#include "fleet/decls_s032.h"

extern unsigned g_103fa5bc, g_103fa5d8, g_103fa5dc, g_103fa5e4;

// @ 0x1024a350 open other: the compiler schedules the global load and stack setup in a different order
Tuple *CgiExpandXtest(Tuple *instr, Tuple **args)
{
    if (instr->dst == 0)
        return instr->next;
    Tuple *reg = MakePhysRegTmpReg(0x161, *(TupleType *)&g_103fa608);
    Tuple *t = MakeInstrNoSrc(0x4f4, InsertBefore, instr, *(TupleType *)&g_103fa608);
    return MakeUnary(0x27b, *(TupleType *)&g_103fa5dc, instr->dst, reg, InsertBefore, instr);
}

// @ 0x1024b290 open other: the compiler keeps different values in registers across the two calls
Tuple *CgiLZPopCnt(unsigned long opcode, Tuple *instr, Tuple **args, TupleType type)
{
    Tuple *leaf = LoForceOprToType(instr, *args, type, *(TupleType *)&g_103fa608);
    Tuple *t = MakeUnary(opcode, *(TupleType *)&g_103fa608, leaf, args[1], InsertBefore, instr);
    AppendDst(t, MakePhysReg(0x161, *(TupleType *)&g_103fa608));
    return t;
}

// @ 0x1024e010 open other: the compiler reuses a register for the physical register number and the tuple
Tuple *CgiReadCR(unsigned long index, Tuple *instr)
{
    Tuple *t = instr->dst;
    if (t == 0 || t->kind == 0xb)
        return instr->next;
    Tuple *reg = MakePhysReg(index, *(TupleType *)&g_103fa5e8);
    t = MakeUnary(0x158, *(TupleType *)&g_103fa5e8, reg, t, InsertBefore, instr);
    if (tls_dcfc == 0 && FWvmSafe == 0)
        AppendSrc(t, MakeSymSet(MscGetSrcPasIndex(instr)));
    return t;
}

// @ 0x1024ec20 open other: the compiler keeps the temporary in a different register across the calls
Tuple *CgiSegmentLimit(Tuple *instr, Tuple **args)
{
    Tuple *tmp = LoMakeTmpVarReg(*(TupleType *)&g_103fa5ec);
    MakeUnary(0x13b, *(TupleType *)&g_103fa5ec, args[0]->next->next, tmp, InsertBefore, instr);
    if (instr->dst == 0) {
        Tuple *t = MakeUnary(0x12c, *(TupleType *)&g_103fa5ec, tmp, args[1], InsertBefore, instr);
        AppendDst(t, MakePhysReg(0x161, *(TupleType *)&g_103fa608));
        return t;
    }
    return instr->next;
}

// @ 0x102499e0 open other: the compiler computes the constant with sete/and instead of sbb/neg
Tuple *CgiDebugBreak(Tuple *instr)
{
    int x = (instr->field_22 == 0x21f) ? 0 : -1;
    x = ((x & 0x29) + 3);
    Tuple *c = MakeIntConst(*(TupleType *)&g_103fa5c4, x);
    Tuple *t = MakeUnaryNoDst(0xfa, *(TupleType *)&g_103fa5c4, c, InsertBefore, instr);
    AppendDst(t, MakePhysReg(0x161, *(TupleType *)&g_103fa608));
    return t;
}

// @ 0x1024e2f0 open other: the compiler computes the register number with sbb/neg instead of a branch
Tuple *CgiReadFSGSBase(Tuple *instr)
{
    int reg = (instr->field_22 < 0x919) ? 0x470 : 0x46f;
    Tuple *old = instr->dst;
    if (old == 0)
        return instr->next;
    UnlinkDst(instr, old);
    Tuple *p = MakePhysReg(0x49 + (reg != 0x46f), *(TupleType *)&g_103fa5c8);
    return MakeUnary(reg, *(TupleType *)&g_103fa5c8, old, p, InsertBefore, instr);
}

// @ 0x1024ee90 open schedule: the compiler pushes the global directly instead of loading it into eax first
Tuple *CgiSimpleIntrinsicMemoryBarrier(Tuple *instr, TupleType type, unsigned long opcode)
{
    Tuple *t = MakeInstr(opcode, InsertBefore, instr, type);
    if (tls_dcfc == 0 && FWvmSafe == 0) {
        AppendSrc(t, MakeSymSet(1));
        AppendDst(t, MakeSymSet(1));
    }
    return t;
}
