// The tuple a symbol's induction use depends on, if the use is of a copyable kind.
struct TupNode;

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
    int field_18;
    TupNode *node;                                 // 0x1c
    int field_20;
    void *sym;                                     // 0x24
};

struct TupNode {
    int field_0;                                   // 0
    int field_4;                                   // 4
    char pad_8[4];
    Tuple *tup;                                    // 0xc
};

struct tagSYM {
    char pad_0[0x1c];
    TupNode *node;                                 // 0x1c
};

// @ 0x1015b3d0 open schedule: the original starts with push ebp / mov ebp,esp / push ecx (a frame with a saved argument), uses `and eax,6` (not `test al,6`), moves the result through esi, and ends in leave/ret; this compiler strips the frame, uses test al,6, returns t->next straight into eax, and adds a second return block. No /O or ltcg setting changed it (same pattern as 0x101e73a0).
Tuple *__fastcall LoptTupConstK(tagSYM *a, tagSYM *b)
{
    Tuple *t = a->node->tup;
    int mask = 1 << t->kind;
    if ((mask &= 6) && t->sym == b) {
        Tuple *result = t->next;
        return result;
    }
    return 0;
}
