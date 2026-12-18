// Does any tup of a block fall inside a loop?
struct LoopBv {
    char field_0[0xb8];
    unsigned first;                                 // 0xb8
};

struct LoopInfo {
    char field_0[0x14];
    LoopBv *start;                                  // 0x14
    LoopBv *end;                                    // 0x18
};

struct tagBLOCK {
    char field_0[0xac];
    LoopInfo *loops;                                // 0xac
};

extern __declspec(thread) unsigned *tls_f684;       // tup -> is in a loop

// @ 0x1018a140 exact
int NColAppearsInLoop(tagBLOCK *block)
{
    LoopInfo *info = block->loops;
    unsigned i = info->start->first;
    unsigned last = info->end->first;
    do {
        if (tls_f684[i])
            return 1;
        i++;
    } while (i <= last);
    return 0;
}
