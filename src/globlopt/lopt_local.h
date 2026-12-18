// Local views of the compiler's loop-optimisation structures, with the field offsets read off 17.00.61030.
// Each of these matching functions declares only the fields and helpers it needs; the shared header keeps
// the declarations in one place so the four large decision functions agree about the same object.
#pragma once

struct tagLOOP;
struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagGOPTLIST;
class Tuple;

struct TupleType {
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

#pragma pack(push, 1)
class Tuple {
public:
    void *vtable;               // 0x00
    union { Tuple *next; void *field_4; }; // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    union { Tuple *prev; void *field_18; }; // 0x18
    void *field_1c;             // 0x1c
    unsigned field_20;          // 0x20
    int field_24;               // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    union { Tuple *src; void *field_30; }; // 0x30
    union { Tuple *dst; void *field_34; }; // 0x34
    int field_38;               // 0x38
    int field_3c;               // 0x3c
    int field_40;               // 0x40
    int field_44;               // 0x44
    unsigned short field_48;    // 0x48
    unsigned short field_4a;    // 0x4a
    int field_4c;               // 0x4c
    int field_50;               // 0x50
    int field_54;               // 0x54
    int field_58;               // 0x58
    int field_5c;               // 0x5c
    int field_60;               // 0x60

    static Tuple *Copy(Tuple *t, int pool);
    static void Free(Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static tagBLOCK *FindBlock(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static void Remove(Tuple *t);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char);
    static Tuple *Init(Tuple *t, Tuple *a);
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYM {
    unsigned bits;              // 0x00
    void *field_4;              // 0x04
    unsigned short field_8;     // 0x08
    unsigned char field_a;      // 0x0a
    unsigned char field_b;      // 0x0b
    void *field_c;              // 0x0c
    void *field_10;             // 0x10
    void *field_14;             // 0x14
    void *field_18;             // 0x18
    void *field_1c;             // 0x1c
    unsigned field_20;          // 0x20
    void *field_24;             // 0x24
    void *field_28;             // 0x28
    void *field_2c;             // 0x2c
    void *field_30;             // 0x30
    void *field_34;             // 0x34
    void *field_38;             // 0x38
    void *field_3c;             // 0x3c
    unsigned char field_40[0x15]; // 0x40
    void *field_55;             // 0x55
    unsigned char field_59[0x7]; // 0x59
    void *field_60;             // 0x60
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagLOOP {
    unsigned char field_0[0x10];  // 0x00
    void *field_10;               // 0x10
    void *field_14;               // 0x14
    void *field_18;               // 0x18
    void *field_1c;               // 0x1c
    void *field_20;               // 0x20
    void *field_24;               // 0x24
    void *field_28;               // 0x28
    void *field_2c;               // 0x2c
    void *field_30;               // 0x30
    void *field_34;               // 0x34
    unsigned char field_38[0x10];
    void *field_48;               // 0x48
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagFUNC {
    unsigned char field_0[0x28];  // 0x00
    void *field_28;               // 0x28
    void *field_2c;               // 0x2c
    void *field_30;               // 0x30
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagGOPTLIST {
    void *field_0;
    void *field_4;
    unsigned char rest[0x18];
};
#pragma pack(pop)

struct tagBLOCK {
    unsigned char field_0[8];
    void *field_8;
    void *field_c;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1c;
    Tuple *first;
    unsigned char field_24[0x18];
    void *field_3c;
};

// Bit-vector helpers.
void *__fastcall BvAllocPbv(int n);
void *__fastcall SbvAlloc();
void __fastcall SbvFree(void *bv);
int __fastcall SbvNextEx(void *bv, void *it);
void __fastcall SbvSetBit(void *bv, unsigned key);
void __fastcall SbvClrBit(void *bv, unsigned key);
unsigned char __fastcall SbvTestBit(void *bv, unsigned key);
Tuple *__fastcall SymKeyToSym(unsigned key);

// Helpers shared by the loop walkers.
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *item);
void __fastcall GoptListFree(tagGOPTLIST *list);
unsigned char __fastcall CanEnreg(Tuple *t);
unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char);
unsigned char __fastcall QuerySideEffectDst(Tuple *t);
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
Tuple *__fastcall ItfGetPas(Tuple *t);
Tuple *__fastcall LoptFindCandidates(tagLOOP *loop, int n);
Tuple *__fastcall LoptGetCandidate();
Tuple *__fastcall LoptFindSymSet(Tuple *t);
Tuple *__fastcall LoptFindIncrementAddSub(Tuple *t);
Tuple *__fastcall LoptGetRegionConstantValue(Tuple *t, tagFUNC *fn);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall LoptGetArg(int n, Tuple *call);
unsigned __fastcall LoptGetBlockMoveInitType(Tuple *t, void *out);
unsigned char __fastcall IsCompatibleWith(void *a, Tuple *b);
unsigned char __fastcall LoptBlockDominatesAllExits(tagBLOCK *b, tagFUNC *fn);
int __fastcall LoptCalcBlockLength(Tuple *t, int a, int b, int c, int d, int e);
Tuple *__fastcall LoptGenerateBlockMoveInit(int a, int b, int c, int d, int e, int f, int g, int h, int i);
unsigned char __fastcall LoptCheckBlockMoveInitInterf(Tuple *a, Tuple *b, Tuple *c, void *d);
int __fastcall ItfInterferenceOffset(void *a, Tuple *b, int c);
Tuple *__fastcall LoptFindSymSet2(Tuple *t);
void __fastcall PogoLoptBlockMoveInit(Tuple *t, void *a, __int64 b, tagLOOP *loop);
int __fastcall InDPStubProcessing();
