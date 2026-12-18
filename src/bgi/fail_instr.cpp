// Instructions that record a failed guard check.
// build: ltcg
#include "fleet/bgi_main.h"

// @ 0x101c7010 open other: the call sequence needs the exact LTCG-dropped arguments of MakeCall and Copy
Tuple *__fastcall IndirectCallCheckFailInstruction(Tuple *instr, Tuple *b)
{
    return b ? b : instr;
}

// @ 0x101c8a80 open other: the call sequence needs the exact LTCG-dropped arguments of MakeCall and Copy
Tuple *__fastcall RangeCheckFailInstruction(Tuple *instr, Tuple *b)
{
    return b ? b : instr;
}

// @ 0x101c9830 open other: the call sequence needs the exact LTCG-dropped arguments of MakeCall and Copy
Tuple *__fastcall WriteCheckFailInstruction(Tuple *instr, unsigned int n, Tuple *b)
{
    return b ? b : instr;
}
