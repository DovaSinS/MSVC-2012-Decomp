// bitvect.obj: bit-vector queries.

struct tagBV {
    unsigned *bits;                                    // 0
    unsigned cBit;                                     // 4
};

// @ 0x101b5ea0 exact
unsigned char FbvAnyCommon(tagBV *a, tagBV *b)
{
    unsigned long n = ((a->cBit >> 8) + 0x3f) >> 6;
    unsigned __int64 *pb = (unsigned __int64 *)b->bits;
    unsigned __int64 *pa = (unsigned __int64 *)a->bits;
    unsigned long i = 0;
    while (i < n) {
        if (*pa & *pb)
            return 1;
        pb++;
        pa++;
        i++;
    }
    return 0;
}
