#include "tuple.h"

void __fastcall assert(const unsigned short *file, int line);
extern "C" const unsigned short g_10028858[];      // the source file's name

// The index of the memory-location set among an instruction's destinations.
// @ 0x10153c20 open regalloc: byte-exact, cold piece included, with `layout 0,3,1,5,7,2/4,6` and the walk in ecx (`reg * ecx`) forced (c2force, cl 17.00 x86)
unsigned MscGetDstPasIndex(Tuple *t)
{
    for (t = t->dst; t; t = t->next) {
        if (t->kind == KIND_PAS)
            return t->field_24;
    }
    assert(g_10028858, 0x1c63);
}
