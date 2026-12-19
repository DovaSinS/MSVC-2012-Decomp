class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct _eh_info {
    char field_0[0x10];
    void *state;
    char field_14[8];
};
class Tuple {
public:
    char field_0[0x2c];
    Tuple *label;
    char field_30[0xc];
    _eh_info *info;
    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
};
extern TupleType g_103fa150;
char *getmem(unsigned pool, unsigned size);

// Makes the instruction that opens a try block with a fault handler.
// @ 0x10182eb0 exact
Tuple *WvmEhMakeTryForFault(Tuple *label)
{
    Tuple *t = Tuple::MakeExcept(0x57d, g_103fa150);
    _eh_info *info = (_eh_info *)getmem(0, sizeof(_eh_info));
    t->info = info;
    info->state = getmem(0, 0x4c);
    t->label = label;
    return t;
}
