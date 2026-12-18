// Tidying the case list and emitting a jump table.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    int f8, fc, f10, f14;
    Tuple *t;
    int rest[11];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    int f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40;
    int rest[4];
};

class TupleType {
public:
    unsigned bits;
};

struct tagPROBEINFO;

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;
extern unsigned g_10016368;

Tuple *__fastcall FindNextInstr(Tuple *);
void __fastcall Remove(Tuple *);
void __fastcall PogoSwCombineCase(casenode_st *, casenode_st *, int);
casenode_st *__fastcall SwCaseIndex(casenode_st *, long);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeTmpBinary(unsigned, TupleType, Tuple *, Tuple *,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeUnary(unsigned, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeTmpCompare(unsigned, TupleType, Tuple *, Tuple *,
                                 void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeBranch(unsigned, Tuple *, Tuple *, void *, int);
Tuple *__fastcall MakeSwitch(TupleType, long, long, void *, void *, Tuple *);
void __fastcall InsertListAfter(Tuple *, Tuple *, int);
void __fastcall InsertAfter2(Tuple *, Tuple *);
void __fastcall Init(void *, long, int);
Tuple *__fastcall Copy(Tuple *, void *);
Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
void __fastcall PogoSetSwitchBranchInfo(Tuple *);
void __fastcall PogoAnnotateValueBranch(Tuple *, long, long, long, long);
Tuple *__fastcall PogoAnnotateValueOpFromPool(Tuple *, long, long, long, long);
void __fastcall PogoSwAnnotateJumpTable(Tuple *, long, long, long, long);
void __fastcall SwMakeCaseList(Tuple *, casenode_st *, long);

#define INSERT InsertAfter2

long __fastcall SwTidyCases(casenode_st *node, int flag);

// @ 0x101662b0 open layout: the search over nodes and the pogo annotation blocks need their placement proven.
Tuple *__fastcall SwJumpTable(casenode_st *node, Tuple *t, long a3, unsigned long a4,
                              unsigned long a5, Tuple *a6, Tuple *a7, int a8,
                              tagPROBEINFO *probe, __int64 a10, __int64 a11)
{
    long index = a3 - 1;
    long low = node->f8;
    long high = node->fc;
    casenode_st *mid = SwCaseIndex(node, index);
    long span = mid->f10 - low;
    long spanHi = mid->f14 - high;

    TupleType type;
    type.bits = (unsigned)a7->f10;
    Tuple *c = MakeIntConst(type, ((__int64)high << 32) | (unsigned)low);
    Tuple *sub = MakeTmpBinary(0x52d, type, a7, c, INSERT, a7);
    Tuple *idx = MakeUnary(0x510, type, sub, sub, INSERT, a7);

    for (casenode_st *p = node; p != 0; p = p->next) {
        p->f8 -= low;
        p->fc -= high;
        p->f10 -= low;
        p->f14 -= high;
    }

    long tableKind = (unsigned short)a7->f10 & 0xfff;
    void *table = 0;
    Init(&table, tableKind, 2);
    Tuple *copied = Copy(idx, &table);
    Tuple *leaf = ChangeLeafType(copied, type);
    Tuple *cmp = MakeTmpCompare(0x53d, type, a7, leaf, INSERT, a7);
    Tuple *branch = MakeBranch(0x546, cmp, (Tuple *)a7->f34, INSERT, 0);

    if (tls_1073c != 0) {
        if (tls_1073c == 1)
            PogoSetSwitchBranchInfo(branch);
        else
            PogoAnnotateValueBranch(branch, a11, a10, a4, a5);
    }

    Tuple *sw = MakeSwitch(type, low, high, a6, a7, branch);
    sw->flags |= 1;
    SwMakeCaseList(sw, node, a3);
    if (tls_1073c == 2) {
        Tuple *op = PogoAnnotateValueOpFromPool(sw, 2, a4, a5, a11);
        op->f20 = 2;
        op->next = a6;
        PogoSwAnnotateJumpTable(op, a10, a11, a4, a5);
    }
    sw->f40 = 0;
    return sw;
}
