// Depth-first order maintenance and dominator fixups.
#include "flowblocks.h"

struct tagGRAPH;
struct tagBV { unsigned int w[2]; };
enum tagMEMPOOL { MEMPOOL_9 = 9 };

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10750;
extern __declspec(thread) int tls_dc48;
extern __declspec(thread) int tls_dc50;
extern unsigned int BIT_masks[];
extern unsigned int g_100013b4[];

void __fastcall GrInitDFOWalk(tagGRAPH *);
void __fastcall FgDeleteTuples(tagBLOCK *, unsigned char);
void __fastcall FgDeleteBlockAndTuples(tagFUNC *, tagBLOCK *);
void __fastcall FgComputeDominatorsGraph(tagFLOWGRAPH *);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
tagBV *__fastcall FbvCreate(tagMEMPOOL, unsigned long);
void __fastcall FbvCopy(tagBV *, tagBV *);
unsigned char __fastcall FbvCmp(tagBV *, tagBV *);
void __fastcall BvFreePbv(tagBV *);
void __fastcall FbvAnd(tagBV *, tagBV *);

// @ 0x10108620 open layout: the original moves the tls != 0 branch and both delete calls into cold blocks; the build keeps them inline and assigns the two loops to different registers
void __fastcall FgThreadDFOAndFreeDeadCode(tagFUNC *func)
{
    tls_10750 = (tls_1073c != 0);
    GrInitDFOWalk((tagGRAPH *)func->graph);
    tagFLOWGRAPH *graph = func->graph;
    Tuple *b = (Tuple *)graph->first;
    for (; b != (Tuple *)graph->last; b = (Tuple *)graph->first) {
        if (b->flags & TUPLE_IS_INSTR)
            FgDeleteTuples(b->block, 0);
        else
            FgDeleteBlockAndTuples(func, b->block);
    }
    for (b = (Tuple *)graph->first; b != (Tuple *)graph->last; b = b->next) {
        if (b->flags & TUPLE_IS_INSTR)
            FgDeleteTuples(b->block, 1);
    }
}

// @ 0x10157110 open layout: the original splits the rebuild and mask loops into cold blocks and uses three stack words; the build keeps them inline
void __fastcall FgCorrectDominatorsGraph(tagFLOWGRAPH *graph)
{
    tagBLOCK *head = graph->first;
    int n = head->number >> 8;
    if (n != tls_dc50) {
        FgFreeDomInfoGraph(graph);
        FgFindDominatorsGraph(graph);
    }
    tagBLOCK *b = graph->first;
    while (b) {
        unsigned int *bits = (unsigned int *)b->marker;
        int words = (n + 0x3f) >> 6;
        for (int i = 0; i < words; ++i) {
            int k = (i & 0x3f);
            bits[i * 2] |= BIT_masks[k];
            bits[i * 2 + 1] |= g_100013b4[k];
        }
        b = b->next;
    }
    FgComputeDominatorsGraph(graph);
}

// @ 0x1006f5c0 open layout: the original places the changed-flag path and the bit-and paths in cold blocks; the build emits them in line with different stack slots
void __fastcall FgCorrectPostDominators2(tagFUNC *func)
{
    tagBV *bv = FbvCreate((tagMEMPOOL)(tls_dc48 + 8), 2);
    tagBLOCK *b = func->graph->last;
    int changed = 0;
    while (b) {
        if (b->number == -1)
            break;
        tagBLOCK *use = (tagBLOCK *)b->loop;
        if (!use)
            break;
        tagBV *v = (tagBV *)use->marker;
        if (!v->w[0])
            FbvCopy(bv, (tagBV *)((Tuple *)b->field_10)->dst);
        tagBLOCK *next = (tagBLOCK *)use->marker;
        if (next)
            FbvAnd(bv, (tagBV *)((Tuple *)next->field_10)->dst);
        else {
            int idx = b->number & 0x3f;
            bv->w[idx >> 5] |= BIT_masks[idx];
            if (FbvCmp((tagBV *)((Tuple *)b->field_10)->src, bv)) {
                changed = 1;
                ((Tuple *)b->field_10)->src = (Tuple *)bv;
                bv = v;
            }
        }
        b = b->next;
    }
    if (!changed)
        BvFreePbv(bv);
}
