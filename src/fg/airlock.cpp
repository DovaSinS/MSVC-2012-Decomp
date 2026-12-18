// Inserting an airlock block on an arc.
#include "flowblocks.h"

struct tagSYMBOL;
extern void __fastcall GrDeleteEdge(tagFLOWGRAPH *g, tagARC *edge);
extern tagBLOCK *__fastcall MakeBlock(void);
extern void __fastcall InsertBefore(tagBLOCK *before, tagBLOCK *node);
extern tagBLOCK *__fastcall FgInsertBlock(tagFUNC *f, tagBLOCK *block, Tuple *t);
extern tagARC *__fastcall FgAddArc(tagFUNC *f, tagBLOCK *from, tagBLOCK *to);
extern int __fastcall FgIsTransferTarget(Tuple *t, Tuple **out);
extern tagSYMBOL *__fastcall newlabel(void);
extern Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *s, tagBLOCK *b);
extern void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *target, int kind);
extern Tuple *__fastcall FgMakeGoto(Tuple *a, Tuple *b);
extern int __fastcall PogoFgAirlockCount(tagFUNC *f, tagARC *a, int *count);
extern __declspec(thread) unsigned long tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) unsigned long tls_dcbc;
extern __declspec(thread) unsigned long tls_dcb0;

// @ 0x100471f0 open other: the build merges the two cold PogoFgAirlockCount paths and keeps the arc weights in registers; the original's [ebp-8]/[ebp-0xc] weights, InsertBefore/FgInsertBlock pair and the FgMakeGoto tail are present
tagBLOCK *__fastcall FgInsertAirlockBlock(tagFUNC *f, tagARC *arc, tagBLOCK *source, tagBLOCK *dest)
{
    int weights[2] = {0, 0};
    if (tls_1073c == 2)
        PogoFgAirlockCount(f, arc, weights);
    weights[0] = *(int *)((char *)arc + 0x18);
    weights[1] = *(int *)((char *)arc + 0x1c);
    if (tls_1073c == 2)
        PogoFgAirlockCount(f, arc, weights);

    GrDeleteEdge(f->graph, arc);
    tagBLOCK *airlock = MakeBlock();
    InsertBefore(source->next, airlock);
    tagBLOCK *inserted = FgInsertBlock(f, airlock, source->marker);
    *(short *)((char *)inserted + 0xbe) = *(short *)((char *)source + 0xbe);
    *(short *)((char *)inserted + 0xc0) = *(short *)((char *)source + 0xc0);
    *(int *)((char *)inserted + 0xd0) = weights[0];
    *(int *)((char *)inserted + 0xd4) = weights[1];
    *(unsigned char *)((char *)inserted + 0xbc) = 1;

    tagARC *a1 = FgAddArc(f, source, inserted);
    *(int *)((char *)a1 + 0x18) = *(int *)((char *)arc + 0x18);
    *(int *)((char *)a1 + 0x1c) = *(int *)((char *)arc + 0x1c);
    *(unsigned char *)((char *)a1 + 0x20) = 1;
    tagARC *a2 = FgAddArc(f, inserted, dest);
    *(int *)((char *)a2 + 0x18) = *(int *)((char *)arc + 0x18);
    *(int *)((char *)a2 + 0x1c) = *(int *)((char *)arc + 0x1c);
    *(unsigned char *)((char *)a2 + 0x20) = 1;

    Tuple *term = (Tuple *)*(void **)((char *)dest + 0x1c);
    if (!term)
        return inserted;

    Tuple *branch = nullptr;
    if (term->kind == 0x1a) {
        Tuple *m = (Tuple *)*(void **)((char *)source + 0x20);
        while (m) {
            unsigned char k = (unsigned char)(1 << m->kind);
            if ((k & 0xa0000) && FgIsTransferTarget(m, &branch)) {
                tagSYMBOL *lbl = newlabel();
                Tuple *lab = FgMakeLabelInBlock(lbl, inserted);
                ReplaceBranchTarget(m, lab, 1);
                break;
            }
            m = m->next;
        }
    }

    Tuple *sym = (Tuple *)*(void **)((char *)term + 0x2c);
    if (sym && (*(unsigned short *)((char *)sym + 0x47) >> 2) & 1) {
        unsigned short f = *(unsigned short *)((char *)sym + 0x47);
        *(unsigned short *)((char *)sym + 0x47) = f & ~4;
        unsigned short g = *(unsigned short *)((char *)*(void **)((char *)source + 0x2c) + 0x47);
        *(unsigned short *)((char *)*(void **)((char *)source + 0x2c) + 0x47) = g | 4;
    }

    Tuple *m = (Tuple *)*(void **)((char *)inserted + 0x20);
    unsigned line = m && *(void **)((char *)m + 0x18)
        ? *(unsigned short *)((char *)*(void **)((char *)m + 0x18) + 0x20) : 0;
    tls_dcbc = line;
    if (line)
        tls_dcb0 = line + *(int *)((char *)f + 0x48);

    Tuple *t2 = (Tuple *)*(void **)((char *)inserted + 0x1c);
    if (*(void **)((char *)t2 + 0x18) != *(void **)((char *)source + 0x20))
        FgMakeGoto(t2, (Tuple *)*(void **)((char *)t2 + 0x18));
    return inserted;
}
