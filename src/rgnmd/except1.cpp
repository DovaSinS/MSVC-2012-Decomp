// rgnmd.obj: region exception recognition.

class Tuple {
public:
    char pad_0[8];
    unsigned opcode;                                   // 8
    unsigned char kind;                                // c
    char pad_d[0x20 - 0xd];
    unsigned field_20;                                 // 20
    char pad_24[0x28 - 0x24];
    void *field_28;                                    // 28
    char pad_2c[0x30 - 0x2c];
    Tuple *src;                                        // 30
    Tuple *dst;                                        // 34
};

struct Inner {
    char pad_0[8];
    unsigned opcode;                                   // 8
};

struct tagREGION {
    char pad_0[4];
    void *field_4;                                     // 4
    void *field_8;                                     // 8
    char pad_c[0x2c - 0xc];
    unsigned char flags;                               // 2c
};

// @ 0x10253890 open regalloc: the original keeps p in ecx, s1 in esi, s2 in edi, temp in eax and materialises the constant 1 in edx; the build uses edx for s1, eax for s2, esi for the temp and materialises 0 in eax. Same instructions otherwise.
int RgnMdIsExcept1(tagREGION *r)
{
    Inner *p;
    Inner *q;
    Tuple *s1;
    Tuple *s2;
    Tuple *x;
    Tuple *t;
    int result;

    if (r->flags & 3)
        return 0;
    p = (Inner *)*(void **)((char *)*(void **)((char *)r + 8) + 4);
    if (p->opcode != 0x13b)
        return 0;
    s1 = *(Tuple **)((char *)p + 0x30);
    if (s1->kind != 7)
        return 0;
    s2 = *(Tuple **)((char *)p + 0x34);
    if (s2->kind != 1)
        return 0;
    x = (Tuple *)*(void **)((char *)s2 + 0x28);
    if (x->field_20 != 0x11)
        return 0;
    result = 1;
    if (*(unsigned *)((char *)s1 + 0x28) != (unsigned)result)
        return 0;
    if (*(unsigned *)((char *)s1 + 0x2c) != 0)
        return 0;
    q = (Inner *)*(void **)((char *)p + 4);
    if (q->opcode != 0x574) {
        result = 0;
    } else {
        t = *(Tuple **)((char *)q + 0x30);
        if (*(void **)((char *)t + 0x28) != *(void **)((char *)s2 + 0x28))
            result = 0;
    }
    return result;
}
