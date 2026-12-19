#include "unwind.h"

struct initil;
enum INIT_TYPE { IT_12 = 0x12 };
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
tagSEGDSCR *UWGetSegDesc(int);

int UWIsSepSeg(tagSEGDSCR *);

// @ 0x10115000 open 94% regalloc: out spills at -12 instead of -8; LTCG preserves the descriptor in ecx but shrinks the frame
initil **UWEmitLocBeforeFL(initil **out, tagFUNCLOC *loc)
{
    tagSEGDSCR *segment = UWGetSegDesc(loc->segment);
    tagSYMBOL *symbol = (tagSYMBOL *)segment->symbol;
    long offset = loc->field_4 - (unsigned char)loc->tuple->field_24;
    if (loc->segment && UWIsSepSeg(segment))
        offset -= segment[-1].base->field_4;
    return InitCreateSymbolicSubrec(out, symbol, offset, 4, IT_12);
}
