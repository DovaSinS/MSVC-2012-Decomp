// Flow-graph edge and block surgery.
#include "flowblocks.h"

struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagLOOP;

extern __declspec(thread) int tls_1073c;

char *__fastcall getmem(unsigned int, unsigned int);
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void __fastcall FgDeleteBlock(tagFUNC *, tagBLOCK *);
void __fastcall LgUpdateTails(tagLOOP *, tagBLOCK *);
__int64 __fastcall PogoNonReturnCount(Tuple *, Tuple *);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

// The extra fields the graph layer keeps after the four arc links.
struct ArcInfo {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned char field_20;
};

// @ 0x10049be0 open layout: the PGO copies of the arc's pogo fields are cold blocks in the original; the build keeps them inline, and its stack slots and register assignment differ
void __fastcall FgChangeSource(tagARC *arc, tagBLOCK *block, tagFUNC *func)
{
    ArcInfo *a = (ArcInfo *)arc;
    int extra = a->field_10;
    tagBLOCK *dest = a->destination;
    int field18 = a->field_18;
    int field1c = a->field_1c;
    unsigned char field20 = a->field_20;
    GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
    ArcInfo *added = (ArcInfo *)FgAddArc(func, block, dest);
    added->field_10 = extra;
    if (tls_1073c == 2) {
        added->field_18 = field18;
        added->field_1c = field1c;
        added->field_20 = field20;
    }
}

// @ 0x100b7280 open layout: the original moves the PGO field copy and the fresh-arc allocation into cold blocks and uses six stack words; the build keeps both inline
void __fastcall FgChangeSink(tagARC *arc, tagBLOCK *block, tagFUNC *func)
{
    ArcInfo *a = (ArcInfo *)arc;
    int extra = a->field_10;
    tagBLOCK *src = a->source;
    int field18 = a->field_18;
    int field1c = a->field_1c;
    unsigned char field20 = a->field_20;
    GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
    tagBLOCK *owner = func->graph->last;
    ArcInfo *added;
    if (owner->marker) {
        added = (ArcInfo *)owner->marker;
        owner->marker = (Tuple *)added->nextOut;
    } else {
        added = (ArcInfo *)getmem(0x24, 0);
    }
    added->nextOut = nullptr;
    added->source = src;
    added->destination = block;
    ((ArcInfo *)src)->field_18 = (int)added;
    block->incoming = (tagARC *)added;
    added->field_14 = -1;
    added->field_20 = 0;
    added->field_18 = 0;
    added->field_1c = 0;
    added->field_10 = extra;
    if (tls_1073c == 2) {
        added->field_18 = field18;
        added->field_1c = field1c;
        added->field_20 = field20;
    }
}

// @ 0x100b71c0 open layout: the original keeps the loop-numbering and pogo blocks out of line; the build emits them inline with different stack slots
void __fastcall FgMergeBlock(tagFUNC *func, tagBLOCK *first, tagBLOCK *second)
{
    FgNumberBlocksHelper(func->graph, (tagSYMBOL *)func, 1);
    tagARC *arc = first->outgoing;
    if (arc) {
        tagBLOCK *tail = arc->destination;
        FgChangeSink((tagARC *)first, tail, func);
        first = tail;
    }
    tagARC *use = (tagARC *)second->loop;
    if (use) {
        if (((ArcInfo *)use)->source == second)
            ((ArcInfo *)use)->source = first;
        else if (((ArcInfo *)use)->destination == second)
            ((ArcInfo *)use)->destination = first;
        else if (use->nextIn && ((ArcInfo *)use->nextIn)->source == second)
            ((ArcInfo *)use->nextIn)->source = first;
        else
            LgUpdateTails((tagLOOP *)second->loop, first);
    }
    if (tls_1073c == 2 && ((ArcInfo *)second)->field_20)
        ((ArcInfo *)first)->field_18 += (int)PogoNonReturnCount((Tuple *)second, (Tuple *)first);
    FgDeleteBlock(func, second);
}
