#include "lur.h"

// @ 0x101d2f30 open  regalloc: counter lives in ecx here, original keeps it in edx; tail test is strength-reduced accordingly
int __fastcall LurLoopWithOneBackEdge(tagLOOP *loop)
{
    ChainNode *p = (ChainNode *)*(char **)((char *)loop->latch + 0x20);
    p = (ChainNode *)*(char **)((char *)p + 0x18);
    p = (ChainNode *)*(char **)((char *)p + 0x30);
    p = (ChainNode *)*(char **)((char *)p + 0x24);
    p = (ChainNode *)*(char **)((char *)p + 0x37);
    p = (ChainNode *)*(char **)((char *)p + 0x30);
    int n = 0;
    while (p) {
        p = (ChainNode *)*(char **)((char *)p + 4);
        ++n;
    }
    if (n > 1)
        return 1;
    return 0;
}

// @ 0x101d1f20 open  layout: empty-exit test placed in a cold block instead of inline
int __fastcall LurBlockDominatesAllExits(tagBLOCK *block, tagLOOP *loop)
{
    LurExit *e = loop->exits;
    if (!e)
        return 0;
    unsigned long bit = block->number;
    while (e) {
        tagBLOCK *b = e->block;
        if (!FbvTestBit((tagBV *)*(char **)((char *)b + 0x9c), bit))
            return 0;
        e = e->next;
    }
    return 1;
}

// @ 0x101d2530 open  frame: original saves ecx in prologue (extra push/pop pair) though the value is copied to edi
Tuple *__fastcall LurExitLabel(tagBLOCK *block)
{
    Tuple *next = *(Tuple **)((char *)block->field_1c + 4);
    if (next->kind == KIND_LABEL)
        return next;
    tagSYMBOL *sym = newlabel();
    Tuple *label = Tuple::MakeLabel(sym);
    label->field_28 = (int)block;
    Tuple::InsertAfter(block->field_1c, label);
    return label;
}

// @ 0x101d2570 open  regalloc: header kept in ecx here, original keeps it in edx with the counter in ecx
Tuple *__fastcall LurFindInsertionPoint(tagLOOP *loop)
{
    int n = 0;
    tagBLOCK *header = loop->header;
    Tuple *b = *(Tuple **)((char *)header + 8);
    while (b) {
        b = b->next;
        ++n;
    }
    if (n <= 2)
        return 0;
    Tuple *p = Tuple::FindNextInstrBB((Tuple *)*(char **)((char *)header + 0x1c));
    while (p) {
        if (p->opcode != 0x529 || p->kind == KIND_BLOCK)
            return p;
        p = p->next;
    }
    return 0;
}
