// The first instruction of a value's component that uses a symbol.
struct tagSYM;

class Tuple {
public:
    void *vtable;                                   // 0x0
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    static Tuple *FindSrcSym(Tuple *, tagSYM *);
};

extern __declspec(thread) Tuple **tls_f654;        // the last tuple of each register component

// @ 0x100c64d0 open regalloc: the original keeps the component index in edx, the component's last tuple in edi and the prior one in eax; this build spreads the same values across edi, edx and eax in a different order.
Tuple *NColFindFirstComponentUse(tagSYM *sym, unsigned component)
{
    Tuple *end = tls_f654[component];
    Tuple *first = tls_f654[component - 1]->next;
    if (first == end->next)
        return end;
    for (Tuple *t = first; ; t = t->next)
        if ((t->flags & 1) && Tuple::FindSrcSym(t, sym))
            return t;
}
