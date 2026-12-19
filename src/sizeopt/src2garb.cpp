// build: ltcg
// Whether an instruction leaves garbage in the high half of its second source.
#include "fleet/tuple_s012.h"

extern int __fastcall SmdOpcodeIsShift(Tuple *);
extern int __fastcall SzoLeafHiZero(Tuple *);

// @ 0x101430e0 open other: whole body; with SmdOpcodeIsShift's body in a `// build: ltcg` file, written so that it does not write ecx, and the block order 0,1,2,3,5,7,6,4 forced, the code is the original's but for its last instruction, a conditional tail jump to SzoLeafHiZero, which tools/lib/compare.py does not compare by name ("a conditional jump out of the function")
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
