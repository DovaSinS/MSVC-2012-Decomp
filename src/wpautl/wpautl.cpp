// build: ltcg
// Whole-program analysis helpers.

class TupleType { public: unsigned bits; };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
};

struct tagSYMBOL;

struct tagSYM {
    char pad[0xc];
    int field_c;                                        // +0xc
};

struct Node1 {
    char pad[0x1c];
    Tuple *start;                                       // +0x1c
};

struct tagFUNC {
    tagSYMBOL *ssr;                                     // +0
    char pad[4];
    Node1 **field_8;                                    // +8
};

struct Inner {
    char pad[0xc];
    int field_c;                                        // +0xc
};

struct Mid {
    char pad[0x24];
    Inner *inner;                                       // +0x24
};

struct tagSYMBOL {
    char pad[0x34];
    unsigned char kind;                                 // +0x34
    char pad2[0xa];
    unsigned char flags;                                // +0x3f
};

int __fastcall WpaSsrIsCtor(tagSYMBOL *s)
{
    if (!s || s->kind != 4 || !(s->flags & 1))
        return 0;
    return 1;
}

// Does `sym` describe the `this` parameter of a constructor?
// @ 0x101ed2a0 open regalloc: the original copies the FindNext result into edx before loading field_2c; the build loads from eax directly
int __fastcall sub_101ed2a0(tagFUNC *func, Tuple *t, tagSYM *sym)
{
    if (!(WpaSsrIsCtor(func->ssr) && !t))
        return 0;
    Tuple *found = Tuple::FindNext((*func->field_8)->start, 0x17);
    Mid *mid = (Mid *)found->field_2c;
    return mid->inner->field_c == sym->field_c;
}
