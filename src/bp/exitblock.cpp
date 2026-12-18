struct tagBLOCK;
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
};

struct tagLOOP {
    char field_0[0x24];
    tagBLOCKLIST *exits;
};

// @ 0x101a12c0 open other: the original clears eax again on failure; the build reuses the null list pointer
int BpIsExitBlock(tagLOOP *loop, tagBLOCK *block)
{
    for (tagBLOCKLIST *exit = loop->exits; exit; exit = exit->next)
        if (exit->block == block)
            return 1;
    return 0;
}
