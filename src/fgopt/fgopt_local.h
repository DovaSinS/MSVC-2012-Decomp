// Local declarations for the fgopt.obj flow-graph decision routines.
// Struct offsets and callee signatures are taken from the public symbols and the disassembly of 17.00.61030.
#pragma once

struct tagARC;
struct tagBLOCK;
struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagFGDAGGRAPH;
struct tagDAGNODE;
struct tagPAS;
struct tagCORSIG;
struct tagGRAPH;
struct tagGRAPHEDGE;

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;        // 0x0e
    unsigned char condition;      // 0x0f
    unsigned bits;                // 0x10  (low half: the type, compared masked with 0xfff)
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    tagBLOCK *block;              // 0x1c
    unsigned short line;          // 0x20
    unsigned short field_22;      // 0x22
    int field_24;                 // 0x24
    int field_28;                 // 0x28
    int field_2c;                 // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    int field_38;                 // 0x38
    int field_3c;                 // 0x3c
    int field_40;                 // 0x40
    int field_44;                 // 0x44
    unsigned short field_48;      // 0x48
    unsigned short field_4a;      // 0x4a
    int field_4c;                 // 0x4c
    int field_50;                 // 0x50
    int field_54;                 // 0x54

    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
    static Tuple *__fastcall FindNextLabelOrInstrBB(Tuple *t);
    static Tuple *__fastcall FindPrevLabelOrInstr(Tuple *t);
    static Tuple *__fastcall FindPrevLabelOrInstrBB(Tuple *t);
    static Tuple *__fastcall FindNextInstr(Tuple *t);
    static Tuple *__fastcall FindPrevInstr(Tuple *t);
    static Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
    static Tuple *__fastcall FindPrev(Tuple *t, unsigned char kind);
    static Tuple *__fastcall FindNextOpcode(Tuple *t, unsigned opcode);
    static Tuple *__fastcall FindPrevOpcode(Tuple *t, unsigned opcode);
    static Tuple *__fastcall FindNextInstrBB(Tuple *t);
    static Tuple *__fastcall FindNextOpcodeBB(Tuple *t, unsigned opcode, unsigned a);
    static Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *t);
    static Tuple *__fastcall FindBlock(Tuple *t);
    static int __fastcall HasBranchLabel(Tuple *t);
    static int __fastcall ListUsesReg(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *sym);
    static unsigned char __fastcall AreSameFinalLeaf(Tuple *a, Tuple *b);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static int __fastcall EquivType(const Tuple &a, const Tuple &b);
    static int __fastcall IsCmov(Tuple *t);
    static void __fastcall SwapSrcs(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list);
    static void __fastcall MoveBefore(Tuple *where, Tuple *t);
    static void __fastcall MoveAfter(Tuple *where, Tuple *t);
    static void __fastcall Remove(Tuple *t, int flags = 0);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Replace(Tuple *t, Tuple *with);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static void __fastcall RemoveDst(Tuple *t, Tuple *dst);
    static void __fastcall ReplaceDst(Tuple *t, Tuple *dst);
    static void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);
    static void __fastcall RemoveBranch(Tuple *t);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
    static Tuple *__fastcall MakeBranch(unsigned opcode, unsigned char cc, Tuple *a, Tuple *b,
                                        Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *__fastcall MakeUnary(unsigned opcode, unsigned a, Tuple *src, Tuple *dst,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeMbUnary(unsigned opcode, unsigned a, Tuple *src, Tuple *dst,
                                         void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeDataAddr(unsigned opcode, tagSYM *sym);
    static Tuple *__fastcall MakeIntConst(unsigned a, __int64 value);
    static Tuple *__fastcall MakePragma(unsigned code);
    static Tuple *__fastcall MakePhysReg(unsigned reg, unsigned a);
    static Tuple *__fastcall MakeTmpUnary(unsigned opcode, unsigned a, Tuple *t,
                                          void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static Tuple *__fastcall CopyUniqueList(Tuple *t, Tuple **out);
};

struct tagBLOCK {
    tagBLOCK *next;             // 0
    tagBLOCK *nextAlt;          // 4
    Tuple *tuples;              // 8
    Tuple *lastTuple;           // 0xc
    char pad_10[0x1c - 0x10];
    int field_1c;               // 0x1c
    Tuple *branchTuple;         // 0x20
    unsigned short line;        // 0x24
    char pad_26[0x38 - 0x26];
    int field_38;               // 0x38
};

struct tagFUNC {
    char pad_0[8];
    tagBLOCK *blocks;           // 8
    char pad_c[0x48 - 0xc];
    int field_48;               // 0x48
};

struct tagDAGNODE {
    char pad_0[0x1c];
    Tuple *atom;                // 0x1c
    char pad_20[0x38 - 0x20];
    int field_38;               // 0x38
};

struct tagFGDAGGRAPH {
    tagDAGNODE *head;           // 0
    tagDAGNODE *field_4;        // 4
    tagDAGNODE *field_8;        // 8
    tagDAGNODE *ready;          // 0xc
    char pad[0x38 - 0x10];
    int field_38;               // 0x38
};

struct tagSYM {
    int kind;                   // 0x00
    char pad_4[0x20];
    void *field_24;             // 0x24
    char pad_28[0x40 - 0x28];
};

struct tagPAS {
    char pad[4];
    Tuple *field_4;
};

extern int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) unsigned char *tls_113f4;
extern __int64 Opcode_dope[];
extern const char TupCCChain[];
extern const char TupCCExclude[];
extern const char TupCCInverse[];
extern const char TupCCReverse[];
extern int g_103e7358;
extern int g_103e7364;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dc68;
extern __declspec(thread) int tls_dc64;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_10770;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_dcec;

unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b);
int __fastcall IsSttniCmp(Tuple *t);
int __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b);
unsigned char __fastcall FgConvertTailRecursionToLoop(tagFUNC *f, tagBLOCK *b, Tuple *call);
unsigned char __fastcall FgCanRemoveLabel(Tuple *t);
unsigned char __fastcall FgBlockHasOnlyFlow(tagBLOCK *b);
int __fastcall ItfKilledInRange(Tuple *a, Tuple *b, tagSYM *c);
int __fastcall ItfSymsTotalInterf(tagSYM *a, tagSYM *b);
tagPAS *__fastcall ItfGetPas(unsigned op);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int c, unsigned short d, unsigned char e);
unsigned __fastcall MapOpcode(unsigned op);
tagSYMBOL *__fastcall newlabel();
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);
void __fastcall FgRemoveBranch(Tuple *t);
Tuple *__fastcall FgMakeGoto(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall FgFindCompare(Tuple *t, Tuple *(__fastcall *fn)(Tuple *), void *ctx);
Tuple *__fastcall FgCompareMergeHelper(Tuple *a, Tuple *b, Tuple *c, int d, int e);
int __fastcall FgCompareMerge(Tuple *a, Tuple *b, Tuple **out);
int __fastcall FgAreSameCompare(Tuple *a, Tuple *b, Tuple *c, int d, int e);
void __fastcall FgInvertConditional(Tuple *t);
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *block, Tuple *t);
tagARC *__fastcall FgAddArc(tagFUNC *f, tagBLOCK *a, tagBLOCK *b);
void __fastcall GrDeleteEdge(tagGRAPH *g, tagGRAPHEDGE *e);
int __fastcall get_kind(tagBLOCK *b);
unsigned char __fastcall FgOnePathToLabel(Tuple *t);
unsigned char __fastcall FgTupInterferesWithJcc(Tuple *a, Tuple *b);
unsigned char __fastcall FgTupInterferesWithCCSetter(tagDAGNODE *a, tagDAGNODE *b, Tuple *t);
Tuple *__fastcall FgDagFindEndTuple(Tuple *a, Tuple *b, Tuple *c);
void __fastcall FgDagInitializeGraphHelper(tagFGDAGGRAPH *g, int flag);
void __fastcall DagBuildGraph(tagFGDAGGRAPH *g, Tuple *t, Tuple *end);
void __fastcall FgDagRemoveUserLabelNodes(tagFGDAGGRAPH *g);
void __fastcall FgDagUseHeadNode(tagFGDAGGRAPH *g, tagDAGNODE *n);
void __fastcall FgDagRemoveFromReadyList(tagFGDAGGRAPH *g, tagDAGNODE *n);
int __fastcall FgDagMoveUserLabels(Tuple *a, Tuple *b, Tuple **out);
void __fastcall FgDoHeadMerge(tagFGDAGGRAPH *a, tagFGDAGGRAPH *b, Tuple *t, Tuple *u, Tuple *v);
void __fastcall FgMergeBlock(tagFUNC *f, tagBLOCK *a, tagBLOCK *b);
tagBLOCK *__fastcall FgInsertAirlockBlock(tagFUNC *f, tagARC *a, tagBLOCK *b, tagBLOCK *c);
tagBLOCK *__fastcall FgInsertSafeAirlockBlock2(tagFUNC *f, tagARC *a, tagBLOCK *b, tagBLOCK *c, tagBLOCK **out);
int __fastcall FgTransferLabelRefs(Tuple *a, Tuple *b);
int __fastcall FgCantCoalesceLabel(Tuple *t);
unsigned char __fastcall FgRemoveLabelIfUnused(Tuple *t);
int __fastcall FgRemoveJumpToNextInstr(Tuple *t, Tuple **out);
int __fastcall FgRemoveChainCondUncondBranches(Tuple *t);
int __fastcall FgFixInvertedBranches(Tuple *t);
int __fastcall FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *f, Tuple *t);
void __fastcall RemoveFromCondSetterList(Tuple *t, Tuple *a);
void __fastcall SetSymbolTagAcrossAssignsInBlock(Tuple *t, Tuple *a);
int __fastcall WvmPromoteStructTemp(Tuple *t, tagCORSIG *sig);
int __fastcall PogoFgAllowTRE(Tuple *t);
void __fastcall PogoFgHandleTRE(tagBLOCK *b, Tuple *t, Tuple *u);
int __fastcall get_ipIsNoReturn(tagSYM *sym);
void __fastcall PogoFgFixJccToJcc(Tuple *a, Tuple *b, int flag);
unsigned char __fastcall CompareDestructors(Tuple *a, Tuple *b);
Tuple *__fastcall AddDestructorGroup(Tuple *t, Tuple *a, void *map);
