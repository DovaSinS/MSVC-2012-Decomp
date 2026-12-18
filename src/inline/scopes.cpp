// Moving a return expression and accumulating the inline benefit of a scope.
#include "fleet/tuple_s012.h"

struct tagFUNC;
struct tagPARAMCMP;
struct tagINLSAVINGS {
    int value;
    char pad[0x10];
};

extern int __fastcall IsDPDebugCodegen();
extern Tuple *__fastcall SduTreeRoot(Tuple *t);
extern int __fastcall TreeKilledBetween(Tuple *t, Tuple *a, Tuple *b);
extern int __fastcall KilledBetween(Tuple *t, Tuple *a, Tuple *b);
extern int __fastcall GoptIntCmpEval(int a, int b, int c, int d, int e, int f);

// @ 0x10192620 open other: the tree-kill tests and the early-out flag checks do not match byte-exactly
int __fastcall CanMoveReturnExpr(Tuple *t, Tuple *use, Tuple *end)
{
    Tuple *s = *(Tuple **)((char *)t + 0x30);
    unsigned char k = s->kind;
    if (((1u << (k & 0x1f)) & 0x180) != 0 || ((1u << (k & 0x1f)) & 0x18) != 0)
        return 0;
    if (IsDPDebugCodegen())
        return 0;
    if (k == 2)
        return 1;
    if (((1u << (k & 0x1f)) & 6) == 0)
        return 1;
    Tuple *inner = *(Tuple **)((char *)s + 0x24);
    if (!*(Tuple **)((char *)inner + 0x18))
        return 1;
    Tuple *root = 0;
    if (end->dst) {
        root = SduTreeRoot(end);
        if ((char *)root - (char *)end)
            root = 0;
    }
    Tuple *tree = *(Tuple **)((char *)inner + 0x18);
    if (TreeKilledBetween(tree, 0, use))
        return 0;
    if (TreeKilledBetween(tree, use, end))
        return 0;
    if (root && TreeKilledBetween(tree, use, root))
        return 1;
    return 1;
}

// @ 0x10100f60 open other: the recursive scope walk and the comparison helper do not match byte-exactly
void __fastcall InlBenefitForScope(tagPARAMCMP (*cmp)[], unsigned long n, Tuple **const ts,
                                  tagINLSAVINGS *savings, unsigned long scale)
{
    if (!ts)
        return;
    for (unsigned i = 0; i < n; ++i) {
        Tuple *t = ((Tuple **)ts)[i];
        if (!t || !(t->flags & 1))
            continue;
        unsigned char k = t->kind;
        if (k & 8) {
            savings->value++;
            continue;
        }
        if (k & 4) {
            savings->value++;
            continue;
        }
        int cmpval = GoptIntCmpEval(k, (int)(*(short *)((char *)t + 0x10)) & 0xfff,
                                    *(int *)((char *)t + 2), 0, *(int *)((char *)t + 0x28), 0);
        if (cmpval) {
            unsigned short w = *(unsigned short *)((char *)t + 0x10);
            if (w)
                savings->value += (unsigned short)((unsigned)w * scale / 0xfffeu);
            continue;
        }
        unsigned short w = *(unsigned short *)((char *)t + 0xe);
        if (w)
            savings->value += (unsigned short)((unsigned)w * scale / 0xfffeu);
        InlBenefitForScope(cmp, *(unsigned short *)((char *)t + 0x14), ts, savings, scale);
        InlBenefitForScope(cmp, *(unsigned short *)((char *)t + 0x12), ts, savings, scale);
    }
}

void __fastcall MergeInlineeLexicalScope(tagFUNC *f, Tuple *t, int flag);
