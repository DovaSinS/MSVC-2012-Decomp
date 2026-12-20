class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    unsigned type;
    char field_14[4];
    Tuple *prev;
    unsigned operandFlags;
    char field_20[4];
    struct tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static int HasVolatile(Tuple *t);
    static int ReadsVolatile(Tuple *t);
};

// 1 when an operand reads volatile memory, itself or through its address.
// @ 0x10064510 forced 0,1,4,5,2,3~
int Tuple::ReadsVolatile(Tuple *t)
{
    return HasVolatile(t) || (((1 << t->kind) & 0x60) && t->src && HasVolatile(t->src));
}
