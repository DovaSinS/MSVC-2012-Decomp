// Whether two loops of the global-register pass share an exit block.

struct ExitBlock;
struct ExitTail {
    ExitBlock *block;                               // 0x0
    ExitTail *next;                                 // 0x4
};
struct tagLOOP {
    char pad_0[8];
    tagLOOP *field_8;                               // 0x8
    char pad_c[0x18];
    ExitTail *tails;                                // 0x24
};

// @ 0x1016bbf0 forced 0,9,10,13,1,4,5,6,7,2,3,8,11,12
int LoopSharesExits(tagLOOP *loop)
{
    for (tagLOOP *l = loop->field_8; l; l = l->field_8) {
        for (ExitTail *a = l->tails; a; a = a->next) {
            for (ExitTail *b = loop->tails; b; b = b->next) {
                if (a->block == b->block)
                    return 1;
            }
        }
    }
    return 0;
}
