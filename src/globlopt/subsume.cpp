// Finding the tuple in a loop's chain whose leaves subsume another tuple's.
class Tuple {
public:
    union { void *vtable; Tuple *ud_link; };       // 0
    Tuple *next;                                   // 4
    char pad_8[0x28];
    Tuple *src;                                    // 0x30

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
};

struct tagLOOP {
    char pad_0[0x30];
    Tuple *chain;                                  // 0x30
};

// @ 0x101ac100 forced 0,3,4,1,2,5,7,6
Tuple *__fastcall LoptGetSubsumeInfo(Tuple *a, tagLOOP *loop)
{
    Tuple *t = loop->chain;
    while (t) {
        Tuple *next = t->next;
        if (!Tuple::CmpLeafs(a, next->src))
            return next;
        t = t->ud_link;
    }
    return 0;
}
