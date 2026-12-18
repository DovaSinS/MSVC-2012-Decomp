// FgEliminateTailRecursionsInPredecessors (fgopt.obj).
struct tagFUNC;
struct tagBLOCK;
struct PredNode {
    char pad_0[4];
    PredNode *next;               // 4
    tagBLOCK *block;              // 8
};
struct tagBLOCK {
    char pad_0[8];
    PredNode *preds;              // 8
};

unsigned char __fastcall FgEliminateTailRecursionInBlock(tagFUNC *f, tagBLOCK *b);

// @ 0x10189260 open frame: the original realigns the stack and accumulates in all of ebx
// The original realigns the stack (push ebp / and esp,-8) and keeps the accumulator in
// the full ebx with movzx/and ebx,1; ours uses only bl and needs no frame. The loop body matches.
unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b)
{
    unsigned char found = 0;
    PredNode *p = b->preds;
    while (p) {
        PredNode *next = p->next;
        found |= FgEliminateTailRecursionInBlock(f, p->block);
        p = next;
    }
    return found;
}
