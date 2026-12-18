// Exception-handling code generation.
#include "fleet/tuple_s087.h"

extern Tuple *g_103fa630;



Tuple *__fastcall MakeLabelRef(Tuple *, int);

// @ 0x10251040 open regalloc: the original spills the second argument to a stack slot; this build keeps it in esi
Tuple *__fastcall EhgMdMakeLocalUnwindArg(int arg, Tuple *b, Tuple *c)
{
    Tuple *bb = b;
    *(unsigned short *)((unsigned char *)c->field_2c + 0x47) |= 1;
    *(unsigned short *)((unsigned char *)c->field_2c + 0x47) |= 8;
    Tuple *label = MakeLabelRef(c, (int)bb);
    TupleType type;
    *(Tuple **)&type = label;
    return Tuple::MakeTmpUnary(0x50d, type, g_103fa630, Tuple::InsertBefore, bb);
}
