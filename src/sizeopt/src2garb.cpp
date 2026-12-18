// build: ltcg
// Whether an instruction leaves garbage in the high half of its second source.
#include "fleet/tuple_s012.h"

extern int __fastcall SmdOpcodeIsShift(Tuple *);
extern int __fastcall SzoLeafHiZero(Tuple *);

// @ 0x101430e0 open other: the original relies on LTCG knowing SmdOpcodeIsShift leaves ecx intact; a separate build must save t in esi
int __fastcall SzoInstrSrc2HiGarb(Tuple *t)
{
    if (t->opcode == 0x530 || t->opcode == 0x537 || SmdOpcodeIsShift(t))
        return 0x38;
    if (t->opcode == 0x531) {
        Tuple *src = t->src;
        if (src->kind == 7)
            return SzoLeafHiZero(src);
    }
    return 0;
}
