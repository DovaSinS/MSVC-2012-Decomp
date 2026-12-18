// bitvect.obj: bit-vector queries.

struct tagBV {
    unsigned *bits;                                    // 0
    unsigned cBit;                                     // 4
};

// @ 0x101b5ea0 open regalloc: the original assigns ebx=a->bits and edi=loop counter; the build assigns ebx=counter and edi=a->bits, with otherwise identical instructions
unsigned char FbvAnyCommon(tagBV *a, tagBV *b)
{
    unsigned *p = b->bits;
    unsigned *q = a->bits;
    int i = 0;
    unsigned n = ((a->cBit >> 8) + 63) >> 6;
    for (; (unsigned)i < n; i++) {
        unsigned x = q[0] & p[0];
        unsigned y = q[1] & p[1];
        if (x | y)
            return true;
        q += 2;
        p += 2;
    }
    return false;
}
