// Clearing the scratch list up to (but not including) a block marker.
// build: ltcg

class Tuple {
public:
    void *vtable;                                  // 0
    Tuple *next;                                   // 4
    int opcode;                                    // 8
    unsigned char kind;                            // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned int type;                             // 0x10
    int field_14;
    Tuple *prev;                                   // 0x18

    static void __fastcall Remove(Tuple *t, int flag);
};

enum { KIND_BLOCK = 0x19 };

int g_scratch_clear_dummy;
__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int flag)
{
    (void)flag;
    g_scratch_clear_dummy = (int)t / 3;
}

// The stub lets the whole-program link drop Remove's unused flag argument; the division keeps edx busy in the callee
// so the caller keeps the next pointer in esi, as the original does.
// @ 0x10193ae0 open schedule: only push esi differs - the original saves it at entry, the build shrink-wraps it into the loop block. for/while/do-while, hoisting next, and /O/ltcg variants did not move it.
void __fastcall LoptScratchPartialClear(Tuple *t)
{
    Tuple *p = t->next;
    Tuple *next = 0;
    while (p) {
        next = p->next;
        if (p->kind != KIND_BLOCK)
            Tuple::Remove(p, 0);
        p = next;
    }
}
