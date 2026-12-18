// Virtual-machine instrinsics and the small helpers that build their tuples.
#include "fleet/decls_s032.h"

// @ 0x1024fb00 open schedule: the original loads the global into eax before the argument pushes and sets ecx after the pops
Tuple *CgiVmInstrWithDst(Tuple *instr, unsigned long opcode)
{
    TupleType ty = *(TupleType *)&g_103fa5ec;
    return CgiVmInstrGenerateDst(instr, MakeInstr(opcode, InsertAfter, instr, ty));
}

// @ 0x1024fb30 open regalloc: the original keeps the argument array and the instruction in ebx/edi across the two helper calls
Tuple *CgiVmInstrWithDstAndSrc(Tuple *instr, unsigned long opcode, Tuple **args)
{
    Tuple *base = CgiGenIndirectionResult(instr, *(TupleType *)&g_103fa5e8, *args, 1);
    TupleType ty = *(TupleType *)&g_103fa5ec;
    return CgiVmInstrGenerateDst(instr, MakeUnaryNoDst(opcode, ty, base, InsertAfter, instr));
}

// @ 0x1024fb80 open schedule: the original interleaves the global loads with the argument pushes
Tuple *CgiVmInv(Tuple *instr, Tuple **args, unsigned long opcode)
{
    Tuple *base = CgiGenIndirectionResult(instr, *(TupleType *)&g_103fa5e8, args[0], 0);
    TupleType ty = *(TupleType *)&g_103fa5ec;
    Tuple *t = MakeInstr(opcode, InsertAfter, instr, ty);
    AppendSrc(t, args[1]);
    AppendSrc(t, base);
    return CgiVmInstrGenerateDst(instr, t);
}

// @ 0x1024fc60 open schedule: the original loads the global into eax before the pushes and sets ecx before the pops
Tuple *CgiVmWrite(Tuple *instr, Tuple **args)
{
    TupleType ty = *(TupleType *)&g_103fa5ec;
    Tuple *t = MakeInstr(0x22e, InsertAfter, instr, ty);
    AppendSrc(t, args[0]);
    AppendSrc(t, args[1]);
    return CgiVmInstrGenerateDst(instr, t);
}

// @ 0x1024fbf0 open regalloc: the original keeps the argument array and instruction in ebx/edi across the calls
Tuple *CgiVmRead(Tuple *instr, Tuple **args)
{
    Tuple *base = CgiGenIndirectionResult(instr, *(TupleType *)&g_103fa5e8, args[1], 0);
    TupleType ty = *(TupleType *)&g_103fa5ec;
    Tuple *t = MakeInstr(0x22d, InsertAfter, instr, ty);
    AppendSrc(t, args[0]);
    AppendDst(t, base);
    return CgiVmInstrGenerateDst(instr, t);
}
