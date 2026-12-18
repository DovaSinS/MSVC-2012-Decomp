// The loop optimiser's scratch list: clear it, and free it for good.
class Tuple {
public:
    void *vtable;
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall Free(Tuple *t);
};

extern __declspec(thread) Tuple *tls_ddec;   // scratch list
extern __declspec(thread) Tuple *tls_ddf0;   // scratch tail
extern __declspec(thread) Tuple *tls_dde4;   // the calculation list

// @ 0x1015bbb0 open  other: the whole-program link drops Remove's unused second argument and puts its call in a cold block; a plain build zeroes edx and calls it inline
void LoptScratchClear()
{
    for (Tuple *t = tls_ddec; t; ) {
        Tuple *next = t->next;
        if (t->kind == 0x19) {
            // a block tuple is kept on the list
        } else {
            Tuple::Remove(t, 0);
        }
        t = next;
    }
}

// @ 0x10160ba0 open  other: the whole-program link drops Remove's unused second argument and puts its call in a cold block; a plain build zeroes edx and calls it inline
void LoptCalcClear()
{
    Tuple *t = tls_dde4;
    if (!t)
        return;
    while (t) {
        Tuple *next = t->next;
        if (t->kind != 0x19)
            Tuple::Remove(t, 0);
        t = next;
    }
}

void LoptScratchTerm();
