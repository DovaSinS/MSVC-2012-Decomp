// Probe temporary variables, from pogo.obj.

// TupleType is passed by value with a copy constructor, so the compiler
// builds the argument in a stack temporary and passes its address
// (see docs/codegen.md on CreateRestrictUserVarDef).
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// The symbol a probe temporary is attached to.
struct tagPogoTmpSymbol {
    unsigned char field_0[0xa];
    unsigned char flags_a;
};

class Tuple {
public:
    unsigned char field_0[0x24];
    tagPogoTmpSymbol *field_24;                     // 0x24, the temporary's symbol
    static Tuple *MakeTmpVar(TupleType type);
};

extern TupleType g_103fa1f4;                        // the default temporary type

// @ 0x102054d0 exact
Tuple *__fastcall PogoMakeProbeTmpVar(TupleType param)
{
    (void)param;
    Tuple *t = Tuple::MakeTmpVar(g_103fa1f4);
    t->field_24->flags_a |= 4;
    return t;
}
