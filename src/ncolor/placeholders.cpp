// Removing a function's placeholder tuples: those of opcode 0x577 that have no operands.
// build: ltcg

class Tuple;
struct tagFUNC;
struct FuncHead {
    void *field_0;
};
struct TupleHead {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c: the function's first tuple
};

// What this reads of a function: the head of its tuple list at +8.
struct tagFUNC {
    char pad_0[8];
    FuncHead *field_8;                              // 0x8
};

// What these read of a tuple (tuple.h has the whole class; Remove is not declared there).
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    char pad_c[0xc];
    Tuple *prev;                                    // 0x18
    char pad_1c[0x14];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static void Remove(Tuple *t, int flag);
};

void Free(void *memory);

// Tuple::Remove's second argument is never read: the original's call passes nothing for it, and the whole-program
// link leaves an argument out only when it can see that the callee never reads it. So it is defined here, not
// reading it either. A stand-in with the callee's meaning, not the original's code (list_edits.cpp has that
// open): it unlinks the tuple and frees it, as the original does, and so does not keep ecx for its caller.
__declspec(noinline) void Tuple::Remove(Tuple *t, int flag)
{
    (void)flag;
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    Free(t);
}

// @ 0x1018a510 open frame: with the original's block order forced (layout 0,1,2,6,7,8,3,4,5) the only difference left is `push esi`: the original pushes it in the prologue, this build delays it past the empty-list exit and gives that exit a `ret` of its own. The call of Remove passes nothing for its int argument only in a whole-program build that sees the callee (GdfRemoveArtificialAssigns and ItfAddBvToPasBvPairs delay a push the same way)
void NColRemovePlaceholders(tagFUNC *func)
{
    Tuple *t = ((TupleHead *)func->field_8->field_0)->first;
    while (t) {
        Tuple *next = t->next;
        if (t->opcode == 0x577)
            if (!t->dst && !t->src)
                Tuple::Remove(t, 0);
        t = next;
    }
}
