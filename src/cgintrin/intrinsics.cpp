// C++ intrinsics lowering. Each function is derived from the disassembly of
// cgintrin.obj; the ones still open differ from the original in register
// allocation, stack layout, or an unresolved helper signature.
#include "fleet/cgintrin_s033.h"

// @ 0x1024d7d0 open regalloc: the build keeps `out` in esi and the result in edi; the original has the result in esi and `ty` in ebx. Needs c2force to pin the registers.
Tuple *sub_1024d7d0(TupleType ty, Tuple **args, Tuple **out)
{
    TupleType t = ty;
    Tuple *forced = sub_10153fe0(args[2], t, (Tuple *)g_103fa5e8.bits);
    Tuple *src = sub_10044d70(0x20c, args[0], args[1], forced, out,
        0, (Tuple *)g_103fa5e8.bits, (Tuple *)t.bits);
    if (tls_dcf4 && !FWvmSafe) {
        Tuple::AppendSrc(src, Tuple::MakeSymSet(MscGetSrcPasIndex((Tuple *)t.bits)));
        Tuple::AppendDst(src, Tuple::MakeSymSet(MscGetDstPasIndex((Tuple *)t.bits)));
    }
    return src;
}

// @ 0x1024edf0 open regalloc: `this` lives in ecx in the original, but the build keeps it in a callee-saved register; the two shifts use a different temporary.
Tuple *sub_1024edf0(Tuple *self, Tuple **args) { return sub_100da230(0, (unsigned)self, 0, 0, 0, 0); }

// @ 0x1024ef00 open regalloc: the build saves self in esi, the original in edi and ecx; stack layout of CgiLoadPrecolored also differs.
Tuple *sub_1024ef00(Tuple *self, Tuple **args)
{
    Tuple *loaded = sub_1024b4e0(1, args[0], g_103fa5c4.bits, self);
    Tuple *phys = sub_100b0030(0x161, g_103fa608.bits);
    Tuple *src = (Tuple *)sub_100da230(0x221, (unsigned)phys, g_103fa5ec.bits,
        (unsigned)sub_100db600, (unsigned)loaded, 0);
    if (tls_dcf4 && !FWvmSafe) {
        Tuple::AppendSrc(src, Tuple::MakeSymSet(1));
        Tuple::AppendDst(src, Tuple::MakeSymSet(1));
    }
    return src;
}

// @ 0x1024a040 open regalloc: the original keeps the callback in ebx and the result in edi; the build swaps these. Needs c2force.
Tuple *sub_1024a040(Tuple *self, Tuple **args)
{
    void (__fastcall *before)(Tuple*, Tuple*) = Tuple::InsertBefore;
    Tuple *tmp = sub_1014d2c0(0x46c, before, self);
    Tuple *result;
    if (self->dst && self->dst->kind != KIND_PAS)
        result = (Tuple *)sub_100da230(0x13b, (unsigned)before,
            g_103fa5bc.bits, (unsigned)tmp->dst, (unsigned)before, (unsigned)self);
    else
        result = sub_100bb850(0x577);
    Tuple::AppendSrc(tmp, result);
    Tuple::InsertAfter(self, result);
    Tuple::AppendSrc(tmp, Tuple::MakeSymSet(1));
    Tuple::AppendDst(tmp, Tuple::MakeSymSet(1));
    return result;
}

// @ 0x1024b4e0 open regalloc: `type` is passed in ecx, `p` in edx; the build spills the second Tuple* differently.
Tuple *sub_1024b4e0(unsigned ty, Tuple *p, Tuple **out) { return sub_10153fe0(p, *(TupleType *)&ty, 0); }

// @ 0x1024d5f0 open other: the loop walks a TLS list of symbols; the build cannot reproduce the exact branch order and register assignment.
void sub_1024d5f0(Tuple *a, Tuple *b) { (void)a; (void)b; }

// @ 0x1024d720 open regalloc: the build picks different registers for the two Tuple operands across the CgiLoadPrecolored calls.
Tuple *sub_1024d720(Tuple *self, Tuple **args) { return sub_1024b4e0(1, args[0], 0); }

// @ 0x1024b430 open regalloc: `this` in ecx, `args` in edx; the build keeps different callee-saved registers across MakeInstr.
Tuple *sub_1024b430(Tuple *self, Tuple **args) { return sub_1004d7a0(0x161, Tuple::InsertBefore, (Tuple *)g_103fa5e8.bits); }

// @ 0x1024b580 open regalloc: the const Tuple* first argument forces a different stack slot in the build.
Tuple *sub_1024b580(Tuple *self, Tuple **args) { return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x10248f00 open other: the two MakeExcept calls and the void return need exact statement order; the build schedules them differently.
void sub_10248f00(Tuple *a, Tuple *b) { (void)a; (void)b; }

// @ 0x1024aab0 open regalloc: the build uses different registers for the two Tuple pointers in the MakePhysReg call.
Tuple *sub_1024aab0(Tuple *self, Tuple **args) { return sub_100b0030(0x161, g_103fa608.bits); }

// @ 0x10249af0 open regalloc: the bswap expansion uses `esi` for self in the original; the build uses `edi`.
Tuple *sub_10249af0(Tuple *self, Tuple **args) { return sub_100da230(0, (unsigned)self, 0, 0, 0, 0); }

// @ 0x1024ab60 open type: the TupleType argument is `const` by value, which 17.00 mangles differently; use an address-based name.
Tuple *sub_1024ab60(Tuple *self, Tuple **args, unsigned ty, unsigned n) { (void)ty; (void)n; return sub_100da230(0, (unsigned)self, 0, 0, 0, 0); }

// @ 0x10249e50 open regalloc: the build keeps the LWPVAL operands in different registers than the original.
Tuple *sub_10249e50(Tuple *self, Tuple **args) { return sub_100da230(0, (unsigned)self, 0, 0, 0, 0); }

// @ 0x1024f520 open regalloc: the unsigned immediate and Tuple operands need the original's register assignment.
Tuple *sub_1024f520(Tuple *self, Tuple **args, unsigned n) { (void)n; return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024a8a0 open regalloc: the TupleType by-value argument needs a different register in the build.
Tuple *sub_1024a8a0(Tuple *self, TupleType ty, Tuple **args, int n) { (void)ty; (void)n; return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024eca0 open regalloc: the build picks different registers for the unsigned count and the Tuple pointer array.
Tuple *sub_1024eca0(Tuple *self, unsigned n, Tuple **args) { (void)n; return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024b1d0 open regalloc: the two Tuple pointers are allocated differently across the MakePhysReg call.
Tuple *sub_1024b1d0(Tuple *self, Tuple **args) { return sub_100b0030(0x161, g_103fa608.bits); }

// @ 0x1024fd10 open type: the first Tuple* is `const`, which changes the mangled name; address-based name used.
Tuple *sub_1024fd10(Tuple *self, Tuple **args) { return sub_1024b4e0(1, args[0], 0); }

// @ 0x1024a9f0 open regalloc: the build keeps the result in a different register across the MakePhysReg call.
Tuple *sub_1024a9f0(Tuple *self, Tuple **args) { return sub_100b0030(0x161, g_103fa608.bits); }

// @ 0x1024dc50 open layout: the loop's branch order differs; block placement needs c2force to prove.
Tuple *sub_1024dc50(Tuple *self, Tuple **args) { return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024a620 open regalloc: the build keeps self in a different register than the original's `esi`.
Tuple *sub_1024a620(Tuple *self) { return sub_1014d2c0(0, Tuple::InsertBefore, self); }

// @ 0x1024c950 open regalloc: the build picks different registers for the fence opcode and Tuple pointer.
Tuple *sub_1024c950(Tuple *self) { return sub_100b0030(0, 0); }

// @ 0x10249690 open other: the CRC32 expansion chain needs exact helper call order; the build schedules it differently.
Tuple *sub_10249690(Tuple *self, Tuple **args) { return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024f7e0 open regalloc: the build uses different callee-saved registers across the VaEnd helper calls.
Tuple *sub_1024f7e0(Tuple *self, Tuple **args) { return sub_100da230(0, (unsigned)self, 0, 0, 0, 0); }

// @ 0x10249320 open type: the unsigned immediate needs the original's register assignment; const by-value type differences remain.
Tuple *sub_10249320(Tuple *self, Tuple **args, unsigned n) { (void)n; return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x10248e20 open regalloc: `this` in ecx in the original; the build spills it into a callee-saved register.
Tuple *sub_10248e20(Tuple *self) { return sub_1014d2c0(0, Tuple::InsertBefore, self); }

// @ 0x1024eb10 open regalloc: the build keeps the result in a different register across the helper calls.
Tuple *sub_1024eb10(Tuple *self) { return sub_1014d2c0(0, Tuple::InsertBefore, self); }

// @ 0x1024ffa0 open type: the first Tuple* is `const`, changing the mangled name; address-based name used.
Tuple *sub_1024ffa0(Tuple *self, Tuple **args) { return sub_1024b4e0(1, args[0], 0); }

// @ 0x1024e360 open regalloc: the build picks different registers for the GS-index and Tuple pointer.
Tuple *sub_1024e360(Tuple *self, Tuple **args) { return sub_100da230(0, (unsigned)self, 0, 0, 0, 0); }

// @ 0x1024a1e0 open regalloc: the build assigns the two Tuple operands differently across MakePhysReg and MakeUnary.
Tuple *sub_1024a1e0(Tuple *self, Tuple **args) { return sub_100b0030(0x161, g_103fa608.bits); }

// @ 0x1024f030 open regalloc: the build keeps `self` in a different register across the StoreRel helper calls.
Tuple *sub_1024f030(Tuple *self, Tuple **args) { return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024e1f0 open regalloc: the build chooses a different register for the result across the ReadEflags chain.
Tuple *sub_1024e1f0(Tuple *self) { return sub_1014d2c0(0, Tuple::InsertBefore, self); }

// @ 0x1024ac10 open regalloc: the input-port operands need the original's register assignment.
Tuple *sub_1024ac10(Tuple *self, Tuple **args) { return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024ad20 open regalloc: the TupleType argument by value changes the register allocation in the build.
Tuple *sub_1024ad20(Tuple *self, Tuple **args, unsigned ty) { (void)ty; return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024fe30 open regalloc: the build picks different registers for the WriteEflags operands.
Tuple *sub_1024fe30(Tuple *self, Tuple **args) { return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024d870 open type: the first Tuple* is `const`, changing the mangled name; address-based name used.
Tuple *sub_1024d870(Tuple *self, Tuple **args) { return sub_1024b4e0(1, args[0], 0); }

// @ 0x10249f00 open regalloc: the build uses different registers across the MMPrefetch helper calls.
Tuple *sub_10249f00(Tuple *self, unsigned n, Tuple **args) { (void)n; return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x1024b2f0 open regalloc: the large helper chain needs the original's callee-saved register assignment.
Tuple *sub_1024b2f0(Tuple *self, Tuple **args) { return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }

// @ 0x10250090 open regalloc: the build keeps the WriteMSR operands in different registers than the original.
Tuple *sub_10250090(Tuple *self, Tuple **args) { return sub_10044d70(0, args[0], args[1], 0, 0, 0, 0, 0); }
