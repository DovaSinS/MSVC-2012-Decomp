// Creating a new global register, for the global-register pass.

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);
extern const unsigned int RegClass[];
extern const unsigned __int64 BIT_masks[];
extern const unsigned int g_100013b4[];

struct tagSYM;
struct BitVec {
    unsigned int base;                              // 0x0
    unsigned int low;                               // 0x4
    unsigned int high;                              // 0x8
    BitVec *next;                                   // 0xc
};
struct GlobregSym {
    unsigned int reg;                               // 0x0
    GlobregSym *field_4;                            // 0x4
    unsigned char byte_8;                           // 0x8
    unsigned char flags_9;                          // 0x9
    char pad_a[0x16];                               // 0xa
    unsigned int number;                            // 0x20
    char pad_24[0x10];                              // 0x24
    GlobregSym *field_34;                           // 0x34
    char pad_38[4];                                 // 0x38
    GlobregSym *field_3c;                           // 0x3c
};
struct TlsState {
    char pad_0[0xca20];
    GlobregSym *byNumber[0x3f0];                    // 0xca20
    char pad_df00[0x20];
    BitVec *byClass[0x20];                          // 0xdf00
    char pad_df80[0x18];
    GlobregSym *freeGlobreg;                        // 0xdf20
    char pad_df24[0x74];
    unsigned int counter;                           // 0xdf98
};

char *__fastcall getmem(unsigned pool, unsigned size);
BitVec *__fastcall SbvAlloc(BitVec *head);

__forceinline TlsState *getTls()
{
    return ((TlsState **)__readfsdword(0x2c))[tls_index];
}

// @ 0x10188eb0 open other: the original allocates a 0x28-byte symbol, keeps a free list at tls+0xdf20, numbers it from tls+0xdf98, finds the per-class bit vector at tls+0xdf00 and links it into tls+0xca20 by number; this build has those fields and calls but its saved registers, stack slots, loop shape and the two cold blocks differ, and the symbol it allocates is sized from getmem(0xf, 0x100)
tagSYM *__fastcall GrgNewGlobreg(tagSYM *sym)
{
    GlobregSym *g = (GlobregSym *)sym;
    if (g->field_3c)
        g = g->field_3c;
    TlsState *tls = getTls();
    GlobregSym *node;
    if (tls->freeGlobreg) {
        node = tls->freeGlobreg;
        tls->freeGlobreg = node->field_34;
    } else {
        node = (GlobregSym *)getmem(0xf, 0x100);
        node->number = tls->counter;
        tls->counter++;
        node->flags_9 |= 1;
        node->field_4 = g;
        node->field_34 = node;
        node->byte_8 = 2;
    }
    unsigned int number = node->number;
    unsigned int regclass = RegClass[(g->reg >> 0xc) & 0x1f];
    unsigned int base = number & 0xffffffc0;
    BitVec *vec = tls->byClass[regclass];
    BitVec **link = &vec;
    while (*link) {
        BitVec *v = *link;
        if (v->base == base) {
            unsigned int index = number & 0x3f;
            v->low |= (unsigned int)BIT_masks[index];
            v->high |= g_100013b4[index];
            break;
        }
        if (v->base > base) {
            BitVec *fresh = SbvAlloc(vec);
            fresh->base = base;
            fresh->next = *link;
            *link = fresh;
            break;
        }
        link = &v->next;
    }
    if (!vec) {
        BitVec *fresh = SbvAlloc(vec);
        fresh->base = base;
        fresh->next = 0;
        vec = fresh;
    }
    node->field_34 = tls->byNumber[number & 0x3ff];
    tls->byNumber[number & 0x3ff] = node;
    return (tagSYM *)node;
}
