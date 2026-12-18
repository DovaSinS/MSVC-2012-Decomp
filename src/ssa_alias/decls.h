// Shared types and declarations for the SSA decision functions of ssa_alias.obj.
// Only the fields the decision code reads are named.
#pragma once

struct Tuple;
struct tagBLOCK;
struct tagARC;
struct tagSYM;
struct tagFUNC;
struct tagOPTRENAME;
struct tagBV;
struct tagSBVNEXTPOS;

enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2, SSACLASS_THREE = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1, SSA_CONTEXT_TWO = 2 };

struct TupleType {
    unsigned bits;
    int IsCompatibleWith(TupleType other) const;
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
    union { Tuple *prev; Tuple *field_18; };
    tagBLOCK *block;
    union { int field_20; struct { unsigned short line; unsigned short field_22; }; };
    union {
        int field_24;
        tagSYM *sym;
        struct { unsigned char byte_24; unsigned char field_25; unsigned short word_26; };
    };
    int field_28;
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

    void set_ssa_DefNo(unsigned value);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static int CmpOpLeafs(Tuple *a, Tuple *b);
    static int CmpMemRefFields(Tuple *a, Tuple *b);
    static int IsOpcodeSignSensitive(unsigned opcode);
};

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};

struct tagBLOCK {
    tagBLOCK *next;
    void *field_4;
    union { tagARC *incoming; tagARC *field_8; };
    tagARC *outgoing;
    int field_10;
    int field_14;
    int flags;
    Tuple *first;
    Tuple *last;
    char pad[0x94];
};

struct tagOPTRENAME {
    int state;
    int field_4;
    Tuple *field_8;
    union { int field_c; tagOPTRENAME *next; };
    int field_10;
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    char pad[0x40];
};

struct tagSBV {
    int field_0;
    unsigned bits0;
    unsigned bits1;
    tagSBV *next;
};

struct tagBV {
    tagSBV *nodes;
    int field_4;
    char pad[0x14];
};

struct tagSBVNEXTPOS {
    int node;
    unsigned bits0;
    unsigned bits1;
};

struct HEntry {
    void *next;
    int hash;
    Tuple *tuple;
};

struct tagWeb {
    int field_0;
    unsigned bits1;
    unsigned bits2;
    tagWeb *next;
    int field_10;
    int field_14;
    int field_18;
};

// Per-thread decision state.
extern __declspec(thread) tagBV **tls_11474;
extern __declspec(thread) tagOPTRENAME **tls_11464;
extern __declspec(thread) void **tls_11460;
extern __declspec(thread) void **tls_11468;
extern __declspec(thread) tagOPTRENAME **tls_11488;
extern __declspec(thread) void **tls_11490;
extern __declspec(thread) int tls_11498;
extern __declspec(thread) int tls_114a0;
extern __declspec(thread) int tls_114b8;
extern __declspec(thread) int tls_114dc;
extern __declspec(thread) int tls_114a8;
extern __declspec(thread) void **tls_1148c;
extern __declspec(thread) int tls_1149c;
extern __declspec(thread) void **tls_11484;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) void *tls_1146c;
extern __declspec(thread) void *tls_11478;
extern __declspec(thread) void *tls_1147c;
extern __declspec(thread) int tls_114c0;
extern __declspec(thread) int tls_114c8;
extern __declspec(thread) unsigned char tls_state[0x11400];

// The per-thread web tables sit just after the thread block's first 8 bytes.
#define WEB_TABLE ((tagWeb **)((unsigned char *)tls_state + 8))

extern int NoCodeGenPass;
extern unsigned RegAttrib[];
extern unsigned long long BIT_masks[];
extern unsigned long long BIT_clear_masks[];
extern unsigned long long g_100011b4[];
extern unsigned long long g_100013b4[];

// Helpers in this and other objects.
int __fastcall SsaOptHshLeaf(Tuple *t);
tagOPTRENAME *__fastcall SsaOptTos(int hash, Tuple *t);
void __fastcall SsaOptRenamePhiArg(Tuple *t, int n);
tagSYM *__fastcall SsaOptUnaliasedScalarSym(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
void __fastcall SsaOptKillWith(void *act);
void __fastcall SsaInsertVirtualDominanceFrontier(tagOPTRENAME *p, tagBLOCK *block, int kind);
unsigned __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvFreeList(tagBV *bv);
tagBV *__fastcall SbvAlloc(void *arg);
int __fastcall GrgIsDummyGlobreg(tagSYM *sym);
void __fastcall SsaOptInsertRho(Tuple *t, Tuple *t2, tagOPTRENAME *def, tagBLOCK *block);
void *__fastcall GetPool();
void __fastcall SsaRealloc(int old, int newSize);
tagSYM *__fastcall SymKeyToSym(unsigned key);
int __fastcall SsaOptIsAliasedRenameCandidate(Tuple *t);
void __fastcall SsaOptKillReaching(Tuple *t, tagBLOCK *block, SSACLASS cls);
void __fastcall SsaLoptRenameInstrUnaliased(Tuple *t, tagBLOCK *block, int ctx);
void __fastcall SsaLoptRenameInstrOperation(Tuple *t, tagBLOCK *block, int arg);
void __fastcall SsaLoptTerminatePartials(tagBLOCK *block);
void __fastcall SsaLoptRenameLval(Tuple *t, Tuple *t2, tagBLOCK *block, int ctx);
void __fastcall SsaLoptPushEntryTup(Tuple *t, tagBLOCK *block, SSACLASS cls);
void __fastcall SsaLoptRenameRval(Tuple *t, Tuple *t2, tagBLOCK *block, SSACLASS cls);
void __fastcall SsaPotentialPRE(Tuple *t, Tuple *t2);
int __fastcall SsaMarkWeb(Tuple *t, tagBV *bv);
void __fastcall SsaIncreaseCurrentVarLimit();
int __fastcall SsaOptHshEa(Tuple *t);
int __fastcall SsaOptHshConst(Tuple *t);
int __fastcall SsaOptHshSymAddr(Tuple *t);
int __fastcall SsaOptHshIndir(Tuple *t);
tagOPTRENAME *__fastcall SsaObtainStackAndBv(Tuple *t, Tuple *t2, tagBV **bv);
tagOPTRENAME *__fastcall SsaOptMaintainAssociateSet(Tuple *t, Tuple *t2, int hash, tagOPTRENAME *a, tagOPTRENAME *b, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaOptCheckAssociateDef(tagOPTRENAME *def, Tuple *t, Tuple *t2, tagBLOCK *block, int kind);

extern "C" void *__fastcall getmem(int fixed, unsigned size);
extern "C" void *__fastcall memset(void *dst, int value, unsigned n);
extern "C" void __fastcall freemem(int pool);
