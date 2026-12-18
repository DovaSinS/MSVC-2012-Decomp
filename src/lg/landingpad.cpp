// lg.obj: decide whether a loop can have a landing pad.

struct tagGRAPHNODE {
    void *field_0;                                     // +0
    void *field_4;                                     // +4
    void *field_8;                                     // +8
    void *field_c;                                     // +c
    char pad_10[0x18 - 0x10];
    int field_18;                                      // +0x18
    void *field_1c;                                    // +0x1c
    void *field_20;                                    // +0x20
    char pad_24[0xac - 0x24];
    int field_ac;                                      // +0xac
};

struct tagLOOP {
    char pad_0[4];
    int field_4;                                       // +4
    int field_8;                                       // +8
    tagGRAPHNODE *field_c;                             // +c
    void *field_10;                                    // +10
    char pad_14[0x4c - 0x14];
    int flags;                                         // +0x4c
};

struct tagFUNC {};

tagGRAPHNODE *GrFindEdge(tagGRAPHNODE *a, tagGRAPHNODE *b);

// @ 0x101cd910 open regalloc: the original keeps c in ecx, uses edx for the loop pointer and falls through a shared epilogue; the build keeps c in edi and returns 1 directly. Off by one byte in the loop tail.
int LgCanMakeLandingPad(tagLOOP *loop, tagFUNC *func)
{
    (void)func;
    if (!loop)
        return 0;
    if (loop->flags & 1)
        return 0;
    tagGRAPHNODE *n = *(tagGRAPHNODE **)((char *)loop + 0x14);
    tagGRAPHNODE *c = (tagGRAPHNODE *)n->field_4;
    tagGRAPHNODE *header = (tagGRAPHNODE *)c->field_1c;
    if ((void *)header == (void *)c->field_20) {
        tagGRAPHNODE *e = (tagGRAPHNODE *)header->field_4;
        if (e->field_ac == loop->field_8) {
            loop->field_c = e;
            loop->field_10 = c;
            c->field_18 |= 0x8000000;
            return 1;
        }
    }
    if (GrFindEdge((tagGRAPHNODE *)loop, c))
        return 0;
    tagGRAPHNODE *x = (tagGRAPHNODE *)c->field_c;
    while (x) {
        tagGRAPHNODE *y = (tagGRAPHNODE *)x->field_c;
        if (y->field_ac == loop->field_8 && !y->field_0)
            return 1;
        x = (tagGRAPHNODE *)x->field_0;
    }
    return 0;
}
