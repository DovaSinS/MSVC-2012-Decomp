// Turning a tuple's full-register move into an xor of two physical halves.
struct tagSYM { char pad_0[0x20]; unsigned field_20; };
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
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

    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
};

extern TupleType *g_103fa2b8;
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall Remove(Tuple *);

// @ 0x101a7da0 open layout: the profile moves the opcode dispatch and the source-half test into the cold area; the two register pairs and the ReplaceDst/ReplaceSrc pair otherwise follow the source
void __fastcall LgoMakeFullRegMov(Tuple *t)
{
    unsigned op = t->opcode;
    if (op != 0x154 && op != 0x159 && op != 0x33e && op != 0x33f && op != 0x342)
        return;
    if (op == 0x33f || !t->src || t->src->next)
        return;

    Tuple *dst = t->dst;
    Tuple *src = t->src;
    tagSYM *dstXmm = MscGetCorrespondingXMMRegister((tagSYM *)dst->field_28, 0);
    Tuple *dstPhys = Tuple::MakePhysReg(dstXmm->field_20, *g_103fa2b8);
    tagSYM *srcXmm = MscGetCorrespondingXMMRegister((tagSYM *)src->field_28, 0);
    Tuple *srcPhys = Tuple::MakePhysReg(srcXmm->field_20, *g_103fa2b8);

    if (((tagSYM *)dstPhys->field_28)->field_20 == ((tagSYM *)srcPhys->field_28)->field_20) {
        Remove(t);
        return;
    }

    t->opcode = MapOpcode(0x13d);
    Tuple::ReplaceDst(t, dst, dstPhys);
    Tuple::ReplaceSrc(t, src, srcPhys);
}
