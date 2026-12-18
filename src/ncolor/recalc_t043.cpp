// Whether a value has to be recoloured: walk the traces of a block and look for the symbol.
struct tagSYM {
    char pad[0x38];
    unsigned index_38;                              // 0x38
};

// A trace on a block's trace list.
struct Trace {
    Trace *next;                                    // 0x0
    char pad_4[0x8];
    unsigned char flags;                            // 0xc
    char pad_d[0x17];
    void *field_24;                                 // 0x24
};

// The block as read here: the trace list is at 0x30.
struct BlockWithTrace {
    char pad[0x30];
    Trace *trace;                                   // 0x30
};

// A candidate, 0x5c bytes, in the table at TLS 0xf640.
struct Candidate {
    int field_8;                                    // 0x8
    char pad_c[0x5c - 0xc];
};

extern __declspec(thread) BlockWithTrace **tls_f654;
extern __declspec(thread) Candidate *tls_f640;

// @ 0x101a4790 open other: the original multiplies the candidate index by 0x54 and then by 0x5c in two imuls; the build folds them into one
int NColShouldRecalc(unsigned block, tagSYM *sym)
{
    Trace *t = tls_f654[block]->trace;
    while (t) {
        if (t->flags == 1) {
            tagSYM *c = *(tagSYM **)((char *)t->field_24 + 0xc);
            if (c == sym)
                return 0;
            Candidate *cand = &tls_f640[(size_t)c->index_38 * 0x54];
            if (cand->field_8 == 0)
                return 0;
        }
        t = t->next;
    }
    return 1;
}
