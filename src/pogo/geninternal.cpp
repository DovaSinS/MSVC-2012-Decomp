// Generating a call to an internal (thunk) symbol.
#include <stddef.h>

struct tagSYMBOL;

// This file declares its own Tuple layout with the two makers it calls.
class Tuple {
public:
    int field_0;
    int field_4;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    tagSYMBOL *field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    static Tuple *__fastcall MakeCodeAddr(unsigned long op, tagSYMBOL *sym);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoNoMDSThunks;

// @ 0x10204210 exact
tagSYMBOL *__fastcall PogoGenInternalCall(Tuple *t, tagSYMBOL *sym)
{
    Tuple *src = t->src;
    tagSYMBOL *result;
    if (PogoNoMDSThunks.value == 0)
        result = *(tagSYMBOL **)((char *)sym + 0xaa);
    else {
        *(unsigned char *)((char *)t + 0x41) |= 2;
        result = sym;
    }
    if (src->kind == 4)
        src->field_24 = result;
    else
        Tuple::ReplaceSrc(t, src, Tuple::MakeCodeAddr(0x505, result));
    return result;
}
