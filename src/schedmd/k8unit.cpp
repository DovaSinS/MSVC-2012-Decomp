// Pick a functional unit for a DAG node on the K8: the node's preferred unit when it is free, otherwise a
// related node whose distance from the current point is small enough.
#include "tuple.h"

struct tagDAGNODE {
    char field_0[0x1c];
    Tuple *atom;                    // 0x1c
    char field_20[0x3e - 0x20];
    unsigned short func_unit;       // 0x3e
};

extern int tls_index;
extern __declspec(thread) short tls_11c00[0x4f5 * 6];
extern __declspec(thread) int tls_11c4c;
extern __declspec(thread) int tls_11444;
extern __declspec(thread) int tls_1144c;
extern __declspec(thread) int tls_11c50;

int SchmdTupRequiresSeparaterResource(Tuple *t, int which, int scanSrc);

// @ 0x100e5950 open other: the original's late block at 0x100e59c4 picks the related node and writes the out parameter; the compiler here folds the availability test differently and cannot keep the distance result in the same registers, so the fallback paths do not come out byte-exact.
short __fastcall SchmdGetK8FuncUnit(tagDAGNODE *node, tagDAGNODE **other, int bias)
{
    short unit = node->func_unit;
    short *p = &tls_11c00[unit * 6];
    if (*(int *)(p + 4) >= p[0]) {
        if (SchmdTupRequiresSeparaterResource(node->atom, 1, 1)) {
            int count = tls_11c4c;
            if (count) {
                int distance = (tls_11444 - count + bias) / 4;
                if (distance % 4 != 2) {
                    int span = tls_1144c - tls_11c50;
                    if ((unsigned)span < 100) {
                        *other = node;
                        return (short)-1;
                    }
                }
            }
        }
    }
    return unit;
}
