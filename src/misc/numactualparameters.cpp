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
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};

// Counts the parameters of a call: leaves defined by one of the two parameter-passing instructions.
// @ 0x10107080 forced 0,7,1,2,3,5,6,8,4~
int MscNumActualParameters(Tuple *call)
{
    int count = 0;
    for (Tuple *arg = call->src->next; arg; arg = arg->next)
        if ((1 << arg->kind) & 6) {
            Tuple *def = arg->sym->def;
            if (def && (def->opcode == 0x50d || def->opcode == 0x524))
                count++;
        }
    return count;
}
