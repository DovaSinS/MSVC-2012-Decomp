// interf.obj: the offset between two interfering tuples.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int __fastcall ItfPasInterferenceOffset(unsigned a, unsigned b, int typeA, int typeB, long *offset);

// @ 0x10155470 forced 0,2,3,4,6,5,1
int __fastcall ItfInterferenceOffset(Tuple *a, Tuple *b, long *offset)
{
    *offset = 0;
    if (ItfPartialInterf(a, b))
        return 1;
    if (a->kind != 6 || b->kind != 6)
        return 0;
    return ItfPasInterferenceOffset(a->field_28, b->field_28, (unsigned short)a->type.bits & 0xfff, (unsigned short)b->type.bits & 0xfff, offset);
}
