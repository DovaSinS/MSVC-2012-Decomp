// src/include/cgintrin.h as fleet session s033 wrote it; its files build with this one
// Declarations for the C++ intrinsics lowering code in cgintrin.obj.
#pragma once

#include "fleet/tuple_s033.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

// Tuple type constants in the compiler's read-only data.
extern TupleType g_103fa5c4;
extern TupleType g_103fa5cc;
extern TupleType g_103fa5dc;
extern TupleType g_103fa5e0;
extern TupleType g_103fa5e4;
extern TupleType g_103fa5e8;
extern TupleType g_103fa5ec;
extern TupleType g_103fa608;
extern TupleType g_103fa5bc;

// Helpers whose original declarations use `const TupleType` by value. The
// 17.00 compiler drops the const from the mangled name, so we refer to them
// by their addresses; the comparison resolves those to the original symbols.
Tuple *__fastcall sub_10044d70(unsigned ty, Tuple *a, Tuple *b,
    Tuple *c, Tuple **d, void (__fastcall *cb)(Tuple*, Tuple*), Tuple *e,
    Tuple *f);
Tuple *__fastcall sub_1004d7a0(unsigned ty,
    void (__fastcall *cb)(Tuple*, Tuple*), Tuple *c);
Tuple *__fastcall sub_100643e0(unsigned ty, tagSYM *sym, long a,
    Tuple *b, Tuple *c, unsigned d);
Tuple *__fastcall sub_10093320(unsigned ty, tagSYM *sym, Tuple *c);
Tuple *__fastcall sub_10093630(unsigned ty, Tuple *a, Tuple *b,
    Tuple *c, void (__fastcall *cb)(Tuple*, Tuple*), Tuple *d);
Tuple *__fastcall sub_100b0030(unsigned ty, unsigned type);
Tuple *__fastcall sub_100bb850(unsigned ty);
Tuple *__fastcall sub_100c0170(unsigned ty, Tuple *a,
    void (__fastcall *cb)(Tuple*, Tuple*), Tuple *c);
Tuple *__fastcall sub_100da230(unsigned ty, unsigned a, unsigned b,
    unsigned cb, unsigned c, unsigned d);
Tuple *__fastcall sub_100e8640(unsigned ty, tagSYM *sym, Tuple *c);
Tuple *__fastcall sub_10102860(unsigned ty, Tuple *a, Tuple *b,
    void (__fastcall *cb)(Tuple*, Tuple*), Tuple *c);
Tuple *__fastcall sub_1014d2c0(unsigned ty,
    void (__fastcall *cb)(Tuple*, Tuple*), Tuple *c);
Tuple *__fastcall sub_101ac8c0(unsigned ty, Tuple *a, Tuple *b,
    Tuple *c, void (__fastcall *cb)(Tuple*, Tuple*), Tuple *d);
Tuple *__fastcall sub_1024b4e0(unsigned ty, Tuple *p, unsigned type,
    Tuple *r);

// Helpers with names we can reproduce exactly.
Tuple *__fastcall sub_10153fe0(Tuple *t, TupleType ty, Tuple *dst);
Tuple *__fastcall LoForceOprToType(Tuple *t, TupleType ty, Tuple *dst);
Tuple *__fastcall LoMakeTmpVarReg(TupleType ty);
Tuple *__fastcall LoAssignResult(Tuple *a, Tuple *b, Tuple *c);
unsigned __fastcall MscGetSrcPasIndex(Tuple *t);
unsigned __fastcall MscGetDstPasIndex(Tuple *t);
Tuple *__fastcall LoMOVorLEA(Tuple *t);
void __fastcall sub_100db600(Tuple *a, Tuple *b);
void __fastcall sub_10111510(Tuple *a, Tuple *b);
tagSYM *__fastcall RegGetSubReg(tagSYM *a, tagSYM *b, int x, int y);
Tuple *__fastcall MakeIntConst(TupleType ty, __int64 value);
Tuple *__fastcall Volatilize(Tuple *t, int n);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, int value, int n);
tagSYM *__fastcall MakeSym(tagSYM *sym, int opcode);
tagSYM *__fastcall newname(short type, unsigned n, int flags, int a, int b);
tagSYM *__fastcall SymMakeUserVar(tagSYM *sym);
int __fastcall iltype(TupleType ty, int a, int b, int c, int d, int e);
TupleType __fastcall Init(int *out, unsigned bits, unsigned width);
Tuple *__fastcall Vol(Tuple *t, int n);
