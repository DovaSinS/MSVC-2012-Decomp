// Removing the tuples of a block, with optional label preservation.
class Tuple {
public:
    char pad_0[4];
    Tuple *next;              // 4
    char pad_8[4];            // 8
    unsigned char kind;       // c
    char pad_d[0xb];          // d
    void *field_18;           // 18
    static void __declspec(noalias) __fastcall Remove(Tuple *, int);
    static void __declspec(noalias) __fastcall RemoveBranch(Tuple *);
    static void __declspec(noalias) __fastcall RemoveLabel(Tuple *);
    static void __declspec(noalias) __fastcall RemoveSwitch(Tuple *);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;             // 1c
    Tuple *last;              // 20
};

// @ 0x1017e5d0 open frame: the build emits a full ebp frame and keeps the flag in a stack slot
void __fastcall FgDeleteTuples(tagBLOCK *block, unsigned char flag)
{
    unsigned char keep = flag;
    Tuple *last = block->last;
    Tuple *t = block->first->next;
    while (t != last) {
        Tuple *next = t->next;
        if (t->kind == 0x11) {
            Tuple::RemoveBranch(t);
        } else if (t->kind == 0x13) {
            Tuple::RemoveSwitch(t);
        } else if (t->kind == 0x1a) {
            if (keep) {
                Tuple::RemoveLabel(t);
                int *p = *(int **)&t->field_18;
                if (p[2] == 0x59e)
                    Tuple::RemoveSwitch(t);
            }
        } else {
            Tuple::Remove(t, 0);
        }
        t = next;
    }
}
