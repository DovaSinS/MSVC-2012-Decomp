// Adding a callee with its call site. Not in build.cpp: a whole-program build would inline CgAddCalleeInteral here.
#include "cg.h"

// @ 0x101b5f00 forced frame align pad
tagCALLGRAPHEDGE *CgAddCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym, unsigned position)
{
    tagCALLGRAPHEDGE *e = CgAddCalleeInteral(node, sym, (int)node);
    if (e)
        CgAddCallSite(e, sym, position);
    return e;
}
