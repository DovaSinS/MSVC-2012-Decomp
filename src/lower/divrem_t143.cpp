// Lowering: division by a power of two and narrowing a floating-point result to an integer.
#include "globopt.h"

extern int tls_index;
extern int security_cookie;
void __fastcall security_check_cookie(unsigned cookie);
extern int Flzero;

__int64 __fastcall our_abs64(int lo, int hi);
int __fastcall FMcompare(void *a, void *b, int flags);
void __fastcall FMrt_r4(void *src, void *dst);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *with);
Tuple *__fastcall Init(void *out, int n, int shift, int kind);
void __fastcall FMrt_r4_(void *src, void *dst);

struct TlsDiv { char pad[0xdd08]; unsigned special; char pad2[0x1073c - 0xdd0c]; unsigned mode; };
extern __declspec(thread) unsigned char tls_0[0x12000];
extern void *FlzeroPtr;

// @ 0x1014d4a0 open other: the original has three intertwined loops over the divisor symbol and keeps the sign test in the cold area; this build expresses the same checks with a single helper and different branches
int __fastcall LoSpecialDivRem(Tuple *t)
{
    if (t->opcode != 0x534)
        return 0;
    unsigned base = t->type.BaseType();
    TlsDiv *st = (TlsDiv *)tls_0;
    Tuple *src = (Tuple *)t->src;
    Tuple *value = src ? (Tuple *)src->next : 0;
    if (base == 2) {
        if (!value || value->kind != 7)
            return 0;
        if (st->special)
            return 0;
        __int64 v = our_abs64(value->field_28, value->field_2c);
        int isPow2 = (int)(v & (v - 1)) == 0;
        return src && isPow2 ? 0 : 1;
    }
    if (base == 1) {
        if (!value || value->kind != 7)
            return 0;
        if (st->mode == 2)
            return 0;
        __int64 v = our_abs64(value->field_28, value->field_2c);
        if (v != 2)
            return 0;
        if (!src)
            return 1;
    } else {
        if ((t->type.bits & 0x1f000) != 0x1000)
            return 0;
        if (!value || value->kind != 7)
            return 0;
        __int64 v = our_abs64(value->field_28, value->field_2c);
        if (v != 2)
            return 0;
        if (src != 0)
            return 1;
        return 0;
    }
    return 0;
}

struct FuncSym { char pad[0x20]; unsigned flags; };
struct FuncBlocks { Tuple *first; };
struct tagFUNC { FuncSym *sym; FuncBlocks *blocks; char rest[0x20]; };

struct TlsFloat { char pad[0x116a0]; unsigned count; };

// @ 0x1014dfb0 open other: the original walks each instruction of the function with a security cookie and three shape-dependent conversion tails; this build expresses the same conversions with a single pass and no cookie
void __fastcall LoTurnFloatIntoInt(tagFUNC *fn)
{
    unsigned cookie = (unsigned)security_cookie ^ 0;
    Tuple *t = fn->blocks->first;
    for (; t; t = t->next) {
        if (t->type.BaseType() != 5 && t->opcode != 0x510) {
            t = (Tuple *)t->next;
            continue;
        }
        Tuple *dst = t->dst;
        if (!dst || dst->kind != 6)
            continue;
        Tuple *src = t->src;
        unsigned char k = src->kind;
        if (k == 8) {
            TlsFloat *st = (TlsFloat *)tls_0;
            if (!FMcompare(src, &Flzero, 0))
                ++st->count;
            TupleType ty;
            ty.bits = t->type.bits & 0xfff;
            Tuple value;
            Init(&value, 2, 0, 0);
            if ((ty.bits & 0xfff) == 8) {
                double d = *(double *)((char *)src + 0x24);
                Tuple *c = MakeIntConst(ty, *(int *)&d);
                ReplaceSrc(t, src, c);
            } else {
                FMrt_r4((void *)((char *)src + 0x24), &value);
            }
        } else if (k == 6) {
            TupleType ty;
            ty.bits = t->type.bits & 0xfff;
            t->type = ty;
            dst->type = ty;
            src->type = ty;
        }
    }
    (void)cookie;
    security_check_cookie(cookie);
}
