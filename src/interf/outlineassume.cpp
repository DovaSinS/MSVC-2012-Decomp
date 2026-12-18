// Moving the body of an assumption tuple out of the main instruction stream.
#include "tuple.h"

extern TupleType g_103e7a9c;

struct FuncRec {
    char pad_0[0x1c];
    Tuple *first;
};
struct FuncPart {
    char pad_0[0x20];
    Tuple *end;
};
struct FuncSlots {
    FuncRec *rec;
    FuncPart *part;
};
struct tagFUNC {
    char pad_0[8];
    FuncSlots *field_8;
};

void __fastcall SduMoveTreeBefore(Tuple *a, Tuple *b);

// @ 0x100525e0 open regalloc: the original reaches Tuple::Remove(t,0) with edx already zero (no xor edx,edx) and hoists the push 0 ahead of GetListTail; the branch on opcode 0x58d is taken with je there, here with jne, and the shared advance does mov eax,[ebp-4]/jmp instead of falling through
void __fastcall ItfOutlineAssumptions(tagFUNC *func)
{
    TupleType ty = g_103e7a9c;
    Tuple *e = Tuple::MakeExcept(0x4f6, ty);
    FuncSlots *slots = func->field_8;
    Tuple *end = slots->part->end;
    Tuple *t = slots->rec->first->next;
    if (t != end) {
        Tuple *stop = end;
        do {
            Tuple *next = t->next;
            if (t->opcode == 0x58d) {
                Tuple *setters = (Tuple *)t->field_3c;
                if (!setters) {
                    Tuple::Remove(t, 0);
                } else {
                    Tuple *body = t->prev;
                    Tuple *tail = Tuple::GetListTail(setters);
                    Tuple::InsertListAfter(tail, e, 0);
                    SduMoveTreeBefore(e, body);
                    Tuple::Unlink(e);
                }
            }
            t = next;
        } while (t != stop);
    }
    Tuple::Free(e);
}
