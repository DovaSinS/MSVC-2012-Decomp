#include "impl.h"

// Count the tuples of each interesting kind in a loop and report the counts
// through the eleven out-parameters.  The original walks the loop's block
// list, then each tuple's source tree, applying a handful of opcode/kind tests.
// @ 0x10087f90 open other: the nested walks, opcode tables and the twelve
// counters are reconstructed, but the compiler schedules and allocates them
// differently (ours is 437 bytes with a 0x7c frame, the original 555 with 0x40).
int __fastcall LurCountTuples(tagLOOP *loop, int *out,
                             int *p1, int *p2, int *p3, int *p4, int *p5, int *p6,
                             int *p7, int *p8, int *p9, int *p10, int *p11)
{
    int *a1 = p1, *a2 = p2, *a3 = p3, *a4 = p4, *a5 = p5, *a6 = p6;
    int *a7 = p7, *a8 = p8, *a9 = p9, *a10 = p10, *a11 = p11;

    int nBlocks = 0;
    int c14 = 0, c30 = 0, c2c = 0, c28 = 0, c24 = 0, c20 = 0, c1c = 0, c10 = 0;
    int c34 = 0;
    Tuple *blk = (Tuple *)loop->header;
    Tuple *latchHead = *(Tuple **)((char *)loop->latch);

    for (; blk != latchHead; blk = *(Tuple **)blk) {
        ++nBlocks;
        Tuple *t = *(Tuple **)((char *)blk + 0x1c);
        for (; t; t = *(Tuple **)((char *)t + 4)) {
            ++c34;
            // A tuple is admissible only if it passes the admissibility test
            // and has the "is instruction" flag.
            if (!LurAdmissibleTuple(t, 0))
                continue;
            if (!(t->flags & 1))
                continue;

            unsigned long base = t->type.bits & 0x1f000;
            int op = t->opcode;
            if (base != 0x5000) {
                if (op == 0x52e) { ++c24; if (op == 0x53d) ++c2c; }
                else if (op == 0x534 || op == 0x535) { ++c24; }
                else if (op == 0x53d) { ++c2c; }
                else if (LurCheapDivision(t, 0)) { ++c10; }
            } else {
                ++c24;
                if (op == 0x53d) ++c2c;
            }
            if (LurIsDoubleIndirLoad(t, 0))
                ++c14;

            // Walk the source tree of the tuple's second operand.
            Tuple *s = t->src;
            if (!s)
                continue;
            unsigned char sk = *(unsigned char *)((char *)s + 0xc);
            unsigned long smask = (1u << sk) & 0x180;
            if (!smask) {
                Tuple *s2 = *(Tuple **)((char *)s + 4);
                unsigned char sk2 = *(unsigned char *)((char *)s2 + 0xc);
                if (!((1u << sk2) & 0x180))
                    ++c28;
            }
        }
    }

    // Write all twelve results back through the out parameters.
    *out = c34;
    int *outs[11] = {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11};
    int vals[11] = {nBlocks, c14, c1c, c10, c24, c20, c28, c2c, c30, c34, c1c};
    for (int i = 0; i < 11; ++i)
        *outs[i] = vals[i];
    return 1;
}
