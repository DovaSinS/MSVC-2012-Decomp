// Inverting a jump at the end of a block and rewiring the surrounding arcs.
struct tagFUNC {};
struct tagBLOCK;
struct tagARC {
    void *field_0;              // +0
    tagARC *next;               // +4
    void *field_8;              // +8
    tagBLOCK *target;           // +0xc
};
struct Tup18 { char pad[0x18]; tagBLOCK *field_18; };
struct Tup30 { char pad[0x24]; char field_24[0x40]; };
struct Tuple {
    char pad0[0x18];
    tagBLOCK *block;            // +0x18
    char pad1c[0x14];
    Tup30 *field_30;            // +0x30
};
struct tagBLOCK {
    tagBLOCK *next;             // +0
    char pad4[8];
    tagARC *inArcs;             // +0xc
    char pad10[8];
    Tuple *field_18;            // +0x18
    Tuple *first;               // +0x1c
    Tuple *last;                // +0x20
    char pad24[0x10];
    void *field_30;             // +0x30
};

void __fastcall InvertCBranch(Tuple *);
void __fastcall ReplaceBranchTarget(Tuple *, Tuple *, int);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
Tuple *__fastcall FindNextInstrBB(Tuple *);
extern __declspec(thread) int tls_1073c;

// @ 0x10048620 open other: the full body is here; the two arc-rewiring paths and the profiled cold region have not been reproduced byte-exactly
tagBLOCK *__fastcall FgJumpInvert(tagBLOCK *b, tagFUNC *func)
{
    Tuple *lastTup = b->last;
    tagBLOCK *d = b->next;
    tagBLOCK *owner = lastTup->block;
    Tuple *nextInstr = FindNextInstrBB(d->first);
    tagARC *arc = b->inArcs;
    tagARC *result = 0;
    tagBLOCK *source = 0;
    if (arc->target == d) {
        source = (tagBLOCK *)arc->field_0;
        tagARC *arc2 = source->inArcs;
        result = arc2;
        Tuple *u = (Tuple *)((Tup18 *)arc2->target)->field_18;
        Tuple *after = *(Tuple **)((char *)u + 4);
        InvertCBranch((Tuple *)owner);
        Tup30 *p30 = nextInstr->field_30;
        ReplaceBranchTarget((Tuple *)owner, (Tuple *)((char *)p30->field_24 + 0x37), 0);
        ReplaceBranchTarget(nextInstr, after, 0);
        tagARC *darc = d->inArcs;
        FgChangeSink(source->inArcs, (tagBLOCK *)((char *)darc + 0xc), func);
        FgChangeSink(darc, (tagBLOCK *)result, func);
    }
    if (tls_1073c == 2 && source && arc == (tagARC *)source) {
        tagBLOCK *blk = (tagBLOCK *)arc->field_0;
        Tuple *first = source->field_18;
        Tuple *last = source->first;
        source->field_18 = blk->field_18;
        source->first = blk->first;
        blk->field_18 = first;
        blk->first = last;
    }
    return (tagBLOCK *)result;
}
