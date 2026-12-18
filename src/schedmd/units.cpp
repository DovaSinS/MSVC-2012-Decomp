// Target-specific scheduling: functional units, issue ports and throughput.
#include "dag.h"

class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char field_d;
    unsigned char field_e;
    unsigned char field_f;
    int field_10;
    int field_14;
    void *field_18;
    void *field_1c;
    int field_20;
    int field_24;
};

extern __declspec(thread) short tls_11c00[0x4f5 * 6];
extern __declspec(thread) unsigned char tls_11cb4;
extern __declspec(thread) unsigned char tls_850;
extern int tls_index;

// Is a functional unit available at the current cycle?
// @ 0x10253ca0 exact
int SchmdFuncUnitAvailable(int unit)
{
    short *p = &tls_11c00[unit * 6];
    return *(int *)(p + 4) < p[0];
}

int SchmdDagIssuePort(tagDAGNODE *node);

// Find the tail of a block, looking through a bounded number of tuples.
// @ 0x10253a70 open
// regalloc: the original keeps `last` in esi, the step count in edx and the
// kind byte in al; every source form here puts the step count in esi or eax.
Tuple *SchmdBlockTailForPreSched(Tuple *start, Tuple *second)
{
    Tuple *last = 0;
    int steps = 0;
    Tuple *t = start;
    while (t) {
        switch (t->kind) {
        case 0x11:
            if (t->opcode == 0x599)
                return (Tuple *)t->field_18;
            break;
        case 0x16:
            return (Tuple *)t->field_18;
        case 0x1a:
            return t;
        }
        if (steps >= 0x50)
            return last;
        last = t;
        t = t->next;
        steps++;
    }
    return last;
}
