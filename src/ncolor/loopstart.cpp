// The first tup of the loop a tup belongs to.
struct tagNCOLBLOCKDATA {
    char field_0[0x24];
    unsigned loopStart;                             // 0x24
    char field_28[0xc];                             // total 0x34
};

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;
extern __declspec(thread) unsigned *tls_f670;       // tup -> enclosing loop level

// @ 0x100c86c0 open regalloc: the loop's `res` and `levels[res]` live in edi/ebx in the original, in esi/edi here; every instruction and the 0x34 block stride are otherwise the same.
unsigned NColGetLoopStart(unsigned tup)
{
    tagNCOLBLOCKDATA *blocks = tls_f648;
    unsigned *levels = tls_f670;
    unsigned res = blocks[tup].loopStart;
    tagNCOLBLOCKDATA *cur = &blocks[tup - 1];
    unsigned best = levels[res];
    unsigned at = cur->loopStart;
    while (best <= levels[at]) {
        res = at;
        cur--;
        at = cur->loopStart;
    }
    return res;
}
