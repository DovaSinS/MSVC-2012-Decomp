// Removing a tuple or replacing it with an xor of its XMM halves.
struct tagBV;
struct tagSYM { char pad_0[0x20]; unsigned field_20; };
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
};

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    int opcode;                                        // 0x08
    unsigned char kind, flags, field_e, condition;     // 0x0c
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    tagBLOCK *block;                                   // 0x1c
    unsigned short line, field_22;                     // 0x20
    int field_24;                                      // 0x24
    int field_28;                                      // 0x28
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *volatile dst;                               // 0x34

    static Tuple *__fastcall MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
};

extern TupleType *g_103e8184, *g_103e8188, *g_103e818c;
extern TupleType *g_103fa2b8;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, tagSYM *, int);
void __fastcall FbvSetBit(tagBV *, unsigned);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned);
void __fastcall Remove(Tuple *);

struct RegBaseInner {
    char pad_0[0x20];
    unsigned baseReg;                                  // +0x20
};
struct RegBaseOuter {
    char pad_0[0x384c];
    RegBaseInner *inner;                               // +0x384c
};
struct TableAt113ec {
    char pad_0[0x113ec];
    RegBaseOuter *outer;                               // +0x113ec
};
extern __declspec(thread) TableAt113ec tls_8;

// @ 0x101a7180 open layout: the profile inverts the four FbvTestBit branches so the convert path falls out of the first test and the all-bits-set return sits in the cold tail; the compiler here keeps the return as the short jump
void __fastcall LgoRemoveOrConvertToXor(Tuple *t, tagBV *a2, tagBV *a3)
{
    Tuple *dst = t->dst;
    if (TupleType::EquivType(t->type, *g_103e8184) ||
        TupleType::EquivType(t->type, *g_103e8188) ||
        TupleType::EquivType(t->type, *g_103e818c) ||
        dst->next != 0)
        return;

    tagSYM *xmm = MscGetCorrespondingXMMRegister((tagSYM *)dst->field_28, 0, (int)g_103fa2b8);
    tagSYM *inner = *(tagSYM **)((char *)xmm + 0xc);
    unsigned reg = inner->field_20 - tls_8.outer->inner->baseReg;
    unsigned bit = reg * 4;

    FbvSetBit(a3, bit + 3);
    unsigned b2 = bit + 2;
    FbvSetBit(a3, b2);
    unsigned b1 = bit + 1;
    FbvSetBit(a3, b1);
    FbvSetBit(a3, bit);

    if (FbvTestBit(a2, bit + 3)) {
        if (FbvTestBit(a2, b2) && FbvTestBit(a2, b1) && FbvTestBit(a2, bit))
            return;
    }

    tagSYM *regSym = MscGetCorrespondingXMMRegister((tagSYM *)dst->field_28, 0, (int)g_103fa2b8);
    Tuple *phys = Tuple::MakePhysReg(regSym->field_20, TupleType());
    Tuple::MakeBinary(0x2b7, TupleType(), phys, phys, phys, Tuple::InsertBefore, t);
    Remove(t);
}
