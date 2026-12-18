// Deciding how to lower a switch: jump table versus linear search.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    int f8, fc, f10, f14;
    Tuple *t;
    int f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    int f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40;
};

struct tagPROBEINFO;
struct tagSYM;

extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_11504;
extern unsigned g_10016368;
extern unsigned Switch_Parameters[];

int __fastcall SwNoDefault(casenode_st *);
long __fastcall SwTidyCases(casenode_st *, int);
Tuple *__fastcall SwChooseMethod(casenode_st *, Tuple *, long, Tuple *, Tuple *,
                                 tagPROBEINFO *, __int64, __int64, int);
Tuple *__fastcall SwBinarySearch(casenode_st *, Tuple **, Tuple *, Tuple *);
Tuple *__fastcall SwJumpTable(casenode_st *, Tuple *, long, unsigned long, unsigned long,
                              Tuple *, Tuple *, int, tagPROBEINFO *, __int64, __int64);
Tuple *__fastcall SwLinearSearch(casenode_st *, Tuple *, long, Tuple *, Tuple *, __int64, long);
Tuple *__fastcall FindNextInstr(Tuple *);
unsigned long __fastcall SwMdJumpTableSize(long, unsigned long, unsigned int);
unsigned long __fastcall SwMdLinearSearchSize(casenode_st *, int);

// @ 0x101655d0 open layout: the profile block that adjusts the case range has to be placed by c2force.
Tuple *__fastcall SwGenSwitch(casenode_st *node, Tuple *t)
{
    unsigned long savedDefault = tls_11504;
    tls_11504 = SwNoDefault(node);
    long count = SwTidyCases(node, 1);
    if (tls_1073c == 2) {
        casenode_st *tail = node->next;
        Tuple *probe = (Tuple *)tail->f28;
        __int64 adjust = ((__int64)node->fc << 32) | (unsigned)node->f38;
        probe->f30 += (long)adjust;
        probe->f34 += (long)(adjust >> 32);
        if (tls_1073c == 2) {
            if (node->f28 || node->f2c) {
                node->f28 = 0;
                node->f2c = 0;
                Tuple *e = (Tuple *)probe->f1c;
                return SwChooseMethod(node, t, 1, e->next, e, (tagPROBEINFO *)probe, adjust, adjust, count);
            }
        }
    }
    tls_11504 = savedDefault;
    return SwChooseMethod(node, t, 0, 0, 0, 0, 0, 0, count);
}

int __fastcall SwUseIgnore(int a1, casenode_st *a2, unsigned long long a3, unsigned long a4, long a5, unsigned int a6, int a7, casenode_st *a8, unsigned long long a9, unsigned long a10, long a11, unsigned int a12);

int __fastcall SwNoDefPossibleCollapseCount(casenode_st *node, Tuple *t);

Tuple *__fastcall SwChooseMethod(casenode_st *node, Tuple *t, long a3, Tuple *a4, Tuple *a5, tagPROBEINFO *probe, __int64 a7, __int64 a8, int a9);
