// Breaking a fall-through arc between two blocks.
#include "flowblocks.h"

struct tagSYMBOL;
extern tagBLOCK *__fastcall FgSplitBlock(tagFUNC *f, tagBLOCK *b, Tuple *t);
extern void __fastcall FgDeleteArcBlks(tagBLOCK *from, tagBLOCK *to, tagFUNC *f);
extern tagARC *__fastcall FgAddArc(tagFUNC *f, tagBLOCK *from, tagBLOCK *to);
extern tagSYMBOL *__fastcall newlabel(void);
extern Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *s, tagBLOCK *b);
extern Tuple *__fastcall FgMakeGoto(Tuple *a, Tuple *b);
extern __declspec(thread) unsigned short tls_dcbc;
extern __declspec(thread) unsigned long tls_dcb0;

// @ 0x101070e0 open other: the build drops the dead ecx push and folds the kind dispatch differently; the TLS line stores and the FgAddArc/FgSplitBlock paths are present but placed differently
tagBLOCK *__fastcall FgBreakFallThrough(tagBLOCK *a, tagBLOCK *b, Tuple *t, tagFUNC *f)
{
    if (!b || !*(void **)((char *)a + 0xc))
        return nullptr;

    unsigned char kind = t->kind;
    unsigned long op = t->opcode;
    if (kind == 0x11) {
        if (t->field_3c)
            return nullptr;
        if (op == 0x54d)
            return nullptr;
        if (op > 0x5bb) {
            if (op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae)
                return nullptr;
            if (op != 0x6af && op != 0x5bb)
                return nullptr;
        }
        return nullptr;
    }
    if (kind == 0x13)
        return nullptr;
    if (kind == 0x12) {
        tagSYMBOL *lbl = newlabel();
        return (tagBLOCK *)FgMakeLabelInBlock(lbl, b);
    }
    if (kind == 0x14) {
        if (op == 0x528)
            return nullptr;
        if (*(unsigned short *)((char *)t + 0x48) == 0xb98)
            return a;
        return nullptr;
    }

    // kind >= 0x15: split b, break the arc and re-thread it through a new branch block.
    Tuple *csetter = *(Tuple **)((char *)b + 0x1c);
    Tuple *head = csetter->next;
    if (*(int *)((char *)head + 8) == 0x590) {
        unsigned short line = *(unsigned short *)((char *)head + 0x20);
        tls_dcbc = line;
        if (line)
            tls_dcb0 = line + *(int *)((char *)f + 0x48);
    }

    Tuple *g = FgMakeGoto(csetter, head);
    tagBLOCK *split = FgSplitBlock(f, b, t);
    *(void **)((char *)split + 0xac) = *(void **)((char *)b + 0xac);
    FgDeleteArcBlks(b, b, f);
    FgAddArc(f, b, split);
    FgAddArc(f, split, b);
    return split;
}
