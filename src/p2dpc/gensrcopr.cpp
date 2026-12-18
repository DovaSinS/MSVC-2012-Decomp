struct tagSYM;
class TupleType {
public:
    int value;
};
class Tuple {
public:
    int field_0, field_4, field_8;
    unsigned char shift;   // 0xc
    int field_10;
    int pad[4];
    struct Inner { int pad[3]; tagSYM *sym; } *field_24;
};

struct DPCCodeEmitter {
protected:
    int __thiscall GenSrcOprReinterpreter(Tuple *);
    static int __fastcall UseArray(tagSYM *);
    void __thiscall GenReinterpreter(TupleType);
};

// @ 0x10232bd0 open schedule: original pushes registers in a different order and keeps this in ebx; logic and offsets match.
int __thiscall DPCCodeEmitter::GenSrcOprReinterpreter(Tuple *t)
{
    int result = 0;
    int type = t->field_10;
    if (((1u << t->shift) & 6) != 0) {
        tagSYM *sym = t->field_24->sym;
        if (UseArray(sym) || *(int *)sym != type) {
            GenReinterpreter(*(TupleType *)&type);
            result = 1;
        }
    }
    return result;
}
