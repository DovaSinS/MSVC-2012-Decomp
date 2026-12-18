// Where to put the widened induction variable of a loop (lur.obj).
#include "lur.h"

// @ 0x1019bb80 open layout: the profiled build keeps the 0x52a test at the top of the loop with an immediate operand and loads edx on the success path before the shared `mov eax,edx; ret`; our compiler rotates the loop, keeps 0x52a in eax across it, and loads eax directly on the success path. while/do/for/switch forms all compile the same way.
Tuple *__fastcall LurFindIvWidenInsertionPoint(tagBLOCK *block)
{
    Tuple *t = block->field_20->ud_link;
    while (t->opcode == 0x52a)
        t = t->ud_link;
    if ((1 << t->kind) & 0xa0000)
        t = t->ud_link;
    if ((t->flags & TUPLE_IS_INSTR) && t->opcode == 0x53d)
        return t->ud_link;
    return t;
}
