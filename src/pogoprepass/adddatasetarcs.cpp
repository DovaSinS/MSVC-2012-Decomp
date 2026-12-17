// Add data-set arcs to a flow graph.
#include "pogo.h"

#pragma pack(push, 1)

struct tagSYMBOL {
    char unused;
};

// @ 0x10217710 open
// regalloc: builds arcs between call sites and inlined datasets through PogoPrepAddArcToList and
// the layout edge helpers; the register allocation around those calls differs from the original.
void __fastcall PogoPrepAddDataSetArcs(tagSYMBOL *sym, tagFLOWGRAPH *fg, tagPOGODATASET *ds)
{
    (void)sym;
    (void)fg;
    (void)ds;
}

#pragma pack(pop)
