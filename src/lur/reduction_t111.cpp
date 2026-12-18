// Recording a reduction a loop unroller found (lur.obj).
#include "lur.h"

struct Reduction {
    Tuple *c;                                  // 0
    Tuple *a;                                  // 4
    Tuple *b;                                  // 8
    Reduction *next;                           // 0xc
};

struct LurState {
    char pad_0[0x58];
    Reduction *reductions;                     // 0x58
};

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x101b09d0 open regalloc: the profiled build keeps the LUR state in EBX, `a` in EDI and `b` in ESI, and puts the head-pointer store before the test of the old head; this compiler uses EBX for `b`, EDI for the state, ESI for `a`, and moves the store into the fall-through path
void __fastcall LurPushReduction(Tuple *a, Tuple *b, Tuple *c, tagLOOP *loop)
{
    LurState *lur = (LurState *)loop->lur;
    Reduction *r = (Reduction *)getmem(0x16, sizeof(Reduction));
    r->next = 0;
    r->c = c;
    r->a = a;
    r->b = b;
    Reduction *old = lur->reductions;
    lur->reductions = r;
    if (old)
        r->next = old;
}
