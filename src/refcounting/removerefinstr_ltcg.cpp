// build: ltcg
// refcounting.obj: RefCounting::RemoveRefInstr, with Tuple::Remove's body in the file: Remove never reads its
// second argument, so the whole-program link leaves edx alone at the call (pass 10, rule A').

struct tagFUNC;
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[10];
    Tuple *prev;
    static void __fastcall Remove(Tuple *, int);
    static void __fastcall Free(Tuple *);
};

class RefCounting {
    static void RemoveEHFromRefInstr(tagFUNC *, Tuple *);
public:
    Tuple *RemoveRefInstr(tagFUNC *, Tuple *);
};

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    Tuple *prev = t->prev;
    prev->next = t->next;
    Tuple *next = t->next;
    next->prev = prev;
    Tuple::Free(t);
}

// @ 0x1008d4b0 exact
Tuple *RefCounting::RemoveRefInstr(tagFUNC *func, Tuple *instr)
{
    RemoveEHFromRefInstr(func, instr);
    Tuple *next = instr->next;
    Tuple::Remove(instr, 0);
    return next;
}
