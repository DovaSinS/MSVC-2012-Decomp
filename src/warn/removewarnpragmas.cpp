// Removes warning pragma tuples from a function's tuple stream.
class Tuple {
public:
    char pad_00[0x04];
    Tuple *next;           // 0x04
    unsigned long opcode;  // 0x08
    static void __fastcall Remove(Tuple *t, int flag);
};

struct tagBLOCK {
    char pad_00[0x1c];
    Tuple *first;          // 0x1c
    Tuple *last;           // 0x20
};

struct tagBLOCKLIST {
    tagBLOCK *head;        // 0x00
    tagBLOCK *tail;        // 0x04
};

struct tagFUNC {
    char pad_00[0x08];
    tagBLOCKLIST *blocks;  // 0x08
};

// @ 0x100a8b70 open 83% other: whole body; original drops Tuple::Remove's unused edx argument under LTCG and splits opcode checks at 0x5a2/0x5a4
void __fastcall WrnRemoveWarnPragmas(tagFUNC *func)
{
    tagBLOCKLIST *blocks = func->blocks;
    Tuple *end = blocks->tail->last;
    Tuple *next;
    for (Tuple *t = blocks->head->first->next; t != end; t = next) {
        unsigned long op = t->opcode;
        next = t->next;
        if (op == 0x52b || op == 0x5a3 || op == 0x5a4 || op == 0x5a7 || op == 0x5a8)
            Tuple::Remove(t, 0);
    }
}
