// Converting a tuple's integer constant to the type of an instruction.
#include "tuple.h"

extern "C" unsigned long __security_cookie;
extern "C" void __cdecl __security_check_cookie(unsigned long);
extern "C" __int64 __cdecl FixIval(__int64, TupleType);
extern "C" TupleType g_103e7930;
extern "C" TupleType g_103e7920;
extern "C" Tuple *__fastcall MakeFloatConst(TupleType, void *);

// build: /GS

// @ 0x10192ca0 open other: the original has a /GS cookie frame and an x87 fild/fadd sequence that the plain build does not emit
Tuple *__fastcall GoptConvertConstant(TupleType type, Tuple *t)
{
    unsigned base = type.BaseType();
    if (((1u << base) & 0x1e) != 0) {
        unsigned lo = (unsigned)t->field_28, hi = (unsigned)t->field_2c;
        __int64 v = FixIval(*(__int64 *)&t->field_28, type);
        t->field_28 = (long)v;
        t->field_2c = (long)(v >> 32);
        if (lo != (unsigned)v || hi != (unsigned)(v >> 32))
            t->field_3c |= 0x10000;
        else
            t->type = type;
        return t;
    }
    unsigned kind = (unsigned)t->type.bits & 0x1f000;
    double d;
    if (kind == 0x1000) {
        GoptConvertConstant(g_103e7930, t);
        d = (double)(__int64)t->field_28;
    } else {
        GoptConvertConstant(g_103e7920, t);
        d = (double)(__int64)(((__int64)t->field_2c << 32) | (unsigned)t->field_28);
    }
    struct Real { double value; } r = { d };
    return MakeFloatConst(type, &r);
}
