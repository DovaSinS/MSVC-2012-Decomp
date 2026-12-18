// Types and declarations shared by the ssa_alias.obj reconstructions. Offsets are from 17.00.61030.
#pragma once

class Tuple;
struct tagBV;
struct tagBLOCK;
struct tagFUNC;
struct tagGRAPH;
struct tagSBVNEXTPOS;

enum SSACLASS { SSACLASS_0 = 0, SSACLASS_1 = 1, SSACLASS_2 = 2 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };
enum tagMEMPOOL { MEMPOOL_14 = 0x14, MEMPOOL_17 = 0x17, MEMPOOL_18 = 0x18, MEMPOOL_1a = 0x1a };

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                                 // 0x8
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;                                      // 0xc
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;                                  // 0x20
    char rest[0x24];                                    // up to 0x44
};

struct tagOPTRENAME {
    int state;                                          // 0x0; 3 means killed
    int field_4;
    Tuple *field_8;
    int field_c;
    int field_10;
    int field_14;
};

struct tagSBVNEXTPOS { int field_0, field_4, field_8; };

struct tagBLOCK {
    char pad[0x1c];
    tagBLOCK *next;                                     // 0x1c
    int field_20;
    char rest[0x54];
};

struct tagFUNC {
    char pad[8];
    tagGRAPH *graph;                                    // 0x8
    char rest[0x50];
};

class TupleType {
public:
    unsigned bits;                                      // 0x10 in Tuple
    int CanEnreg();
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18
    tagBLOCK *block;                                    // 0x1c
    unsigned field_20;                                  // 0x20
    unsigned field_22;                                  // 0x22
    unsigned field_24;                                  // 0x24
    void *field_28;                                     // 0x28
    unsigned field_2c;                                  // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    unsigned field_38, field_3c, field_40, field_44;

    static int HasBranchLabel(Tuple *t);
};

struct SsaUse {
    Tuple *use;                                         // 0x0, pointer to the operand slot
    void *sym;                                          // 0x4, the owning tuple
};

struct SsaDefUses {
    unsigned count;                                     // 0x0
    unsigned capacity;                                  // 0x4
    SsaUse *list;                                       // 0x8
};

struct SymOperand {                                     // a symbol operand stored in Tuple.field_24
    char pad[0xc];                                      // 0x00
    tagSYM *sym;                                        // 0x0c
    char pad2[0x18];                                    // 0x10
    unsigned value;                                     // 0x28
};

struct HshEntry {
    HshEntry *next;                                     // 0x0
    int value;                                          // 0x4
    Tuple *tuple;                                       // 0x8
};

struct SsaKillObject {
    int state;                                          // 0x0; 3 means killed
    int field_4[4];
    struct tagKillAct *child;                           // 0x14
};
struct tagKillAct {
    SsaKillObject *object;                              // 0x0
    tagKillAct *next;                                   // 0x4
};

// Thread-local state, offsets in the thread's data block.
extern __declspec(thread) int tls_index;
extern __declspec(thread) SsaDefUses *tls_114cc;        // def/no -> use list, 12 bytes each
extern __declspec(thread) void **tls_11460;             // kill objects by symbol hash
extern __declspec(thread) void **tls_11464;
extern __declspec(thread) char **tls_11468;
extern __declspec(thread) void **tls_11474;
extern __declspec(thread) tagBV *tls_11478;
extern __declspec(thread) tagBV *tls_1147c;
extern __declspec(thread) tagSYM **tls_11488;           // rval defno -> symbol
extern __declspec(thread) void **tls_11490;             // reg/unaliased symbol hash table
extern __declspec(thread) HshEntry **tls_11494;         // symbol-address hash table
extern __declspec(thread) int tls_11498;
extern __declspec(thread) int tls_114a0;
extern __declspec(thread) int tls_114a4;
extern __declspec(thread) int tls_114b8;
extern __declspec(thread) void **tls_114bc;             // list of cmov indirects
extern __declspec(thread) int *tls_114d0;               // dominator array
extern __declspec(thread) unsigned tls_114d4;           // dominator count
extern __declspec(thread) unsigned tls_dc50;            // block count
extern __declspec(thread) void *tls_114ec;
extern __declspec(thread) void *tls_114f0;
extern __declspec(thread) void *tls_114f4;
extern __declspec(thread) unsigned tls_114dc;           // forward-edge count
extern __declspec(thread) unsigned tls_114e0;           // forward-edge capacity
extern __declspec(thread) char *tls_113f4;              // symbol table base

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern const unsigned char RegAttrib[];
extern const unsigned long long BIT_clear_masks[];
extern const unsigned long long g_100011b4[];

extern "C" void *__fastcall getmem(int fixed, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
extern "C" void *__cdecl memmove(void *dst, const void *src, unsigned n);

int __fastcall SsaCmpTupleTrees(Tuple *a, Tuple *b);
void __fastcall GrInitUnvisited(tagGRAPH *g);
void __fastcall GrInitUnvisited2(tagGRAPH *g);
void __fastcall SsaDeriveDomTree(tagBLOCK *b);
void *__fastcall BvAllocPbv(tagMEMPOOL pool);
unsigned __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned bit);
int __fastcall SsaOptHshLeaf(Tuple *t);
int __fastcall SsaDetermineIndirBucket(Tuple *t);
Tuple *__fastcall SsaDeriveLvalDef(Tuple *t, Tuple *out);
int __fastcall SsaIgnoreSrcMd(Tuple *a, Tuple *b);
tagOPTRENAME *__fastcall SsaOptTos(int hash, Tuple *t);
tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
void __fastcall SsaOptWireRvalUse(Tuple *a, Tuple *b, int n, tagBLOCK *block, tagOPTRENAME *ren);
void __fastcall SsaGoptCseWithPhi(tagBLOCK *block, Tuple *a, Tuple *b, tagOPTRENAME *ren);
void __fastcall SsaVisitExpressionTree(Tuple *t);
int __fastcall CanEnreg(TupleType *t);
Tuple *__fastcall SsaRewriteAliasedDef(Tuple *t, Tuple **out);
Tuple *__fastcall SsaRewriteAliasedUse(Tuple *t, Tuple *dst, Tuple *b);
void __fastcall SsaSearchCmovIndirs(tagFUNC *func, tagBLOCK *block, Tuple *t);
int __fastcall SsaValidateCmovBlock(tagBLOCK *block, Tuple *t);
void __fastcall SsaOptKillWithRegSet(Tuple *t1, Tuple *t2, tagBLOCK *block);
void __fastcall SsaOptKillWith(struct tagKillAct *act);
void __fastcall SsaLoptRenameRval(Tuple *t1, Tuple *t2, tagBLOCK *block, SSACLASS cls);
void __fastcall SsaLoptRenameLval(Tuple *t1, Tuple *t2, tagBLOCK *block, int n);
void __fastcall SsaOptKillReaching(Tuple *t, tagBLOCK *block, SSACLASS cls);
void __fastcall SsaOptRenameOperation(Tuple *t, tagBLOCK *block);
