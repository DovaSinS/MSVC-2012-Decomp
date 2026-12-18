// Generating the instructions that initialise a block move.

enum TyBaseType;
enum TyFEAlign;

typedef void (__fastcall *TupleBinOp)(struct Tuple *, struct Tuple *);

class TupleType {
public:
    unsigned bits;
    void Initialize(TyBaseType b, unsigned short a, TyFEAlign e) { Init(b, a, e); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct TupleTypeBits { unsigned bits; };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *a);
    static Tuple *__fastcall MakeSymSet(unsigned set);
    static Tuple *__fastcall MakeTmpUnary(unsigned long op, TupleType type, Tuple *t,
                                         void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeIntrinsic(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                           Tuple *c, Tuple *d, Tuple *e, unsigned short n,
                                           TupleBinOp fn, Tuple *extra);
};

extern TupleType g_103e7908;
extern TupleType g_103e7910;
extern __declspec(thread) char tls_8;

#define TS ((char *)&tls_8)
#define TLS_SET (*(int *)(TS + 0x123ec))
#define DC98 (*(TupleType *)(TS + 0xdc98))

unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall GoptGenerateConvert(TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall MakeTmpReg(TupleType type);
Tuple *__fastcall MakeMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              TupleBinOp fn, Tuple *extra);
void __fastcall LoptAppendBlockMoveInitType(Tuple *t, TupleType type, unsigned char flag);

// @ 0x10157e20 open schedule: the original loads fs:[0x2c] before __tls_index and keeps the thread base in ecx; the build reverses the loads, keeps it in ebx and picks different callee-saved registers.
Tuple *__fastcall LoptGenerateBlockMoveInit(Tuple *a, unsigned b, unsigned char c,
                                            Tuple *d, unsigned e, unsigned char f, TupleType type,
                                            unsigned char g, Tuple *where, Tuple *func)
{
    unsigned short n;
    TupleType cand;
    if (LoptIsRegionConstant(d)) {
        n = 0xad;
        cand = g_103e7910;
        if (TLS_SET) {
            n = 0xac;
            cand = DC98;
        }
    } else {
        n = 0xac;
        cand = DC98;
    }

    char *volatile ts = TS;
    TupleType init;
    init.Initialize((TyBaseType)2, TLS_SET ? 4 : 8, (TyFEAlign)(int)ts);

    Tuple *v1 = GoptGenerateConvert(init, where, func);
    d = GoptGenerateConvert(cand, d, func);
    where = GoptGenerateConvert(DC98, a, func);
    v1 = Tuple::MakeTmpUnary(0x50d, init, v1, &Tuple::InsertBefore, func);

    unsigned candBase = cand.BaseType();
    Tuple *result;
    Tuple *lastTmp = v1;
    if (candBase == 6 || candBase == 7) {
        Tuple *reg = MakeTmpReg(cand);
        __int64 size = (unsigned)(cand.bits & 0xfff);
        Tuple *ic = Tuple::MakeIntConst(g_103e7908, size);
        result = MakeMbUnary(0x524, cand, reg, d, ic, &Tuple::InsertBefore, func);
        *(Tuple **)((char *)reg->field_24 + 0x18) = result;
    } else {
        Tuple *t2 = Tuple::MakeTmpUnary(0x50d, cand, d, &Tuple::InsertBefore, func);
        Tuple *t3 = Tuple::MakeTmpUnary(0x50d, DC98, where, &Tuple::InsertBefore, func);
        result = Tuple::MakeIntrinsic(0x50d, g_103e7908, 0, t3->dst, t2->dst, v1->dst,
                                      0, n, &Tuple::InsertBefore, func);
        Tuple *ic = Tuple::MakeIntConst(g_103e7908, (__int64)1 << (unsigned char)(c - 1));
        lastTmp = Tuple::MakeTmpUnary(0x50d, g_103e7908, ic, &Tuple::InsertBefore, v1);
        Tuple::AppendSrc(result, lastTmp->dst);
    }

    if (n == 0xac) {
        Tuple *ic = Tuple::MakeIntConst(g_103e7908, (__int64)1 << (unsigned char)(f - 1));
        Tuple *t5 = Tuple::MakeTmpUnary(0x50d, g_103e7908, ic, &Tuple::InsertBefore, lastTmp);
        Tuple::AppendSrc(result, t5->dst);
        Tuple::AppendSrc(result, Tuple::MakeSymSet(e));
    } else {
        Tuple::AppendDst(result, Tuple::MakeSymSet(b));
    }
    LoptAppendBlockMoveInitType(result, type, g);
    return result;
}
