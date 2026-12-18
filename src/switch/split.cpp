// build: ltcg
// Splitting a switch's case list into smaller pieces.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    int f8;                 // +8  low case value
    int fc;                 // +c  high case value
    int f10;                // +10 low instruction index
    int f14;                // +14 high instruction index
    Tuple *t;               // +18
    int rest[11];           // +1c .. +47
};

struct tagPROBEINFO;

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dd08;
extern unsigned g_10016368;
extern unsigned Switch_Parameters[];

long __fastcall SwSplit(casenode_st *, long, long, unsigned __int64);
long __fastcall SwJumpTableSplit(casenode_st *, long, long, unsigned __int64);
casenode_st *__fastcall SwCaseIndex(casenode_st *, long);

// @ 0x10167470 open regalloc: the build keeps the node in esi and the index pointer in ecx; the original keeps them in edi and esi.
void __fastcall SwSplitList(casenode_st *node, long a2, long a3, unsigned __int64 a4,
                            casenode_st **out, long *indexOut)
{
    long r = SwSplit(node, a3, a2, a4);
    long k = r - 1;
    *indexOut = k;
    if (k == a3)
        *indexOut = a3 / 2;
    *out = SwCaseIndex(node, *indexOut);
}

// @ 0x101674b0 open layout: the hot path calls SwJumpTableSplit; the cold path walks the list and needs its block order proven.
long __fastcall SwSplit(casenode_st *node, long a2, long a3, unsigned __int64 a4)
{
    if (tls_dd08 != 0)
        return SwJumpTableSplit(node, a2, 0, 0);

    long splits = 1;
    long remaining = a2 - 1;
    if (remaining == 0)
        return splits;

    casenode_st *p = node->next;
    long low = node->f8;
    long high = node->fc;
    while (remaining != 0) {
        long width = p->f10 - low;
        long top = p->fc;
        top += (p->f8 < low) ? -1 : 0;
        if (width < 0 || (width == 0 && top < high) ||
            (width == 0 && top == high && p->f10 <= p->f8))
            break;

        long mid = p->f8;
        long midHi = p->fc;
        mid += mid;
        midHi = (midHi << 1) | (mid >> 31);
        mid -= low;
        midHi -= (low < 0) ? 1 : 0;
        midHi -= high;
        casenode_st *q = p->next;
        if (midHi < q->fc || (midHi == q->fc && mid >= q->f8)) {
            long step = p->f8 - node->f8 + 1;
            low = p->f8;
            high = p->fc;
            p = q;
            --remaining;
            ++splits;
        } else {
            break;
        }
    }

    int limit = Switch_Parameters[tls_dd08 == 0 ? 0 : 16];
    return splits <= limit ? a2 + 1 : splits + 1;
}

long __fastcall SwJumpTableSplit(casenode_st *node, long a2, long a3, unsigned __int64 a4);
