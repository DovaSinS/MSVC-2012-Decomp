// Size estimates for the two ways of lowering a switch.
// @ 0x10254150 exact
unsigned long __fastcall SwMdJumpTableSize(long a1, unsigned long a2, unsigned int a3)
{
    unsigned long n = a2 * 4;
    unsigned long r = a3 < 0x100 ? a2 + 4 * (a3 + 4) : n;
    if (a2 > 0x1fffffff)
        return 0x1fffffff;
    unsigned long v = n < r ? n : r;
    unsigned long b = (unsigned char)a2;
    return v + 0x22 + ((b - a2) != 0 ? 3 : 0);
}

// @ 0x102541a0 open regalloc: cdq byte-fitting idiom and ebx/esi/edi loop registers not reproduced
class TupleType {
public:
    unsigned bits;
};
class Tuple;
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    int f8, fc, f10, f14;
    Tuple *t;
    int rest[11];
};
extern unsigned g_103fa864;
unsigned long __fastcall SwMdDoCmpAsSub(casenode_st *, int, TupleType);

unsigned long __fastcall SwMdLinearSearchSize(casenode_st *node, int n)
{
    TupleType tp;
    tp.bits = g_103fa864;
    unsigned long base = SwMdDoCmpAsSub(node, n, tp);
    unsigned long size = 0;
    casenode_st *p = node;
    for (int i = n; i != 0; --i) {
        int c = ((unsigned char)p->f8 == (unsigned int)p->f8 &&
                 (int)(signed char)(unsigned char)p->f8 == p->fc) ? 3 : 6;
        size += c + 2;
        if (p->f8 != p->f10 || p->fc != p->f14) {
            int d = ((unsigned char)p->f10 == (unsigned int)p->f10 &&
                     (int)(signed char)(unsigned char)p->f10 == p->f14) ? 3 : 6;
            size += d + 2;
        }
        p = p->next;
    }
    return size - base;
}
