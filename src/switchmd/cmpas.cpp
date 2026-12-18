// Size saved by turning comparisons into subtractions.
// @ 0x10165bb0 open regalloc: the original keeps the case value in esi and prev in ebx with only two stack slots; this build puts the value in ebx and prev on the stack, reloads node->lo in the byte test, and uses a 32-bit compare of the type bits instead of cmp ax,8; test edx,edx is also placed after that check
extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

class TupleType {
public:
    unsigned bits;
};

struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 lo, hi;
};

extern int FWvmSafe;

unsigned long __fastcall SwMdDoCmpAsSub(casenode_st *node, int n, TupleType tp)
{
    unsigned long result = 0;
    int prev = 0;
    char *tls = *(char **)(__readfsdword(0x2c) + tls_index * 4);
    if (*(int *)(tls + 0xdcf4) == 0 || FWvmSafe != 0 || (tp.bits & 0xfff) > 8)
        return 0;

    while (n != 0) {
        int rest = n - 1;
        int v = (int)node->lo;
        if (node->lo != node->hi ||
            node->lo != (__int64)v ||
            v < prev)
            return 0;
        int diff = v - prev;
        if (diff == 1)
            ++result;
        if (node->lo != (__int64)(signed char)node->lo) {
            if ((signed char)diff == diff)
                result += (tp.bits & 0xfff) - 1;
        }
        node = node->next;
        n = rest;
        prev = v;
    }
    return result;
}
