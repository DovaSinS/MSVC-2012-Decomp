// Deciding how to lower a switch: jump table versus linear search.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    int f8, fc, f10, f14;
    Tuple *t;
    int rest[11];
};

struct tagSYM;

extern __declspec(thread) int tls_dd08;

unsigned long __fastcall SwMdJumpTableSize(long, unsigned long, unsigned int);
unsigned long __fastcall SwMdLinearSearchSize(casenode_st *, int);

// @ 0x101e65f0 open other: jump-table switch over twelve parameters; cases not yet reconstructed
int __fastcall SwUseIgnore(int a1, casenode_st *a2, unsigned long long a3, unsigned long a4,
                           long a5, unsigned int a6, int a7, casenode_st *a8,
                           unsigned long long a9, unsigned long a10, long a11, unsigned int a12)
{
    return 0;
}

// @ 0x101e6490 open other: long chain of FindNextInstr checks not yet reconstructed
int __fastcall SwNoDefPossibleCollapseCount(casenode_st *node, Tuple *t)
{
    return 0;
}
