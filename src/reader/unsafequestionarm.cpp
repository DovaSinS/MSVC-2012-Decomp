struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[10];
    Tuple *prev;
    int type;
    char field_20[4];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
};
unsigned char MscUnsafeQuestionArmLeaf(Tuple *t);
unsigned char RdrUnsafeQuestionArm1(Tuple *t, int);

// Whether an arm of ?: must stay behind its condition.
// @ 0x101132f0 forced 0,1,2,3,7,8,5,6~,4
unsigned char RdrUnsafeQuestionArm(Tuple *t, int empty)
{
    if (t && !empty) {
        if ((1 << t->kind) & 0xffe) {
            if (MscUnsafeQuestionArmLeaf(t))
                return 1;
        } else {
            for (; t; t = t->prev)
                if (RdrUnsafeQuestionArm1(t, 0))
                    return 1;
        }
    }
    return 0;
}
