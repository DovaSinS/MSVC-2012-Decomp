// Local declarations for the inline.obj decision functions. The Tuple layout is the one in tuple.h;
// the static members are declared here so their public names come out right.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagTUPLELIST;

class TupleType {
public:
    unsigned bits;
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    union { void *block; int field_1c; };
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *s, Tuple **out);
    static void __fastcall Remove(Tuple *t);
    static void __fastcall Free(Tuple *t);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall MakeInstr(unsigned long op, TupleType type,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *s);
    static Tuple *__fastcall MakeReg(unsigned long reg, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple *__fastcall MakeDataAddr(unsigned long op, tagSYM *s);
    static Tuple *__fastcall MakeFloatConst(TupleType type, void *value);
    static Tuple *__fastcall MakeUserVar(tagSYMBOL *s);
    static Tuple *__fastcall FindMemRef(Tuple *t, Tuple *tup, Tuple **out);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall MoveExpr(Tuple *t, Tuple *s);
    static void __fastcall RemoveDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *a, Tuple *b);
    static void __fastcall UnlinkSrc(Tuple *t, Tuple *a, Tuple *b);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
    static void __fastcall SetManagedInfoFromTuple(Tuple *t, Tuple *a, Tuple *b);
    void set_isGcPtrRef(unsigned char v);
};

extern int __fastcall KilledOrRefdBetween(Tuple *a, Tuple *b, Tuple *c);
extern void __fastcall SymFree(tagSYM *s);
extern int __fastcall WrnUpdateMarklist(tagTUPLELIST **list, Tuple *a, Tuple *b);
extern int __fastcall WrnLookforCrossPtrSuccessPath(Tuple *t, void *out);
