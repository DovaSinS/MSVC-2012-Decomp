// build: ltcg /Ob1
// The pool argument of Tuple::Copy is an enum in the public symbol.
enum tagMEMPOOL { DefaultPool = 0 };
struct Subscript;
struct Coefficient;
struct VectInfo;
class Tuple {
public:
    char field_0[0x14];
    Subscript *subscripts;
    char field_18[0x18];
    Tuple *src;
    char field_34[8];
    VectInfo *info;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};
struct VectInfo {
    char field_0[0x20];
    Tuple *iv;
};
struct Coefficient {
    Coefficient *next;
    Tuple *iv;
    Tuple *addend;
    int field_c;
    Tuple *factor;
    int field_14, field_18;
};
struct Subscript {
    Subscript *next;
    Coefficient *coefficients;
    int field_8;
    Tuple *expression;
    char field_10[0x1c];
    int number;
    char field_30[3];
    unsigned char field_33;
};
class DataDependence {
    static void DD_ConvertPointerToArray(Tuple *, Tuple *, Tuple *, Tuple *);
    static Subscript *DD_CreateNPushSubscript(Tuple *);
    static Coefficient *DD_CreateNPushCoeff(Subscript *, Tuple *);
};
char *getmem(unsigned, unsigned);

// As in loops.cpp, the coefficient constructor ignores its expression.
Coefficient *DataDependence::DD_CreateNPushCoeff(Subscript *sub, Tuple *)
{
    Coefficient *coeff = (Coefficient *)getmem(0x21, sizeof(Coefficient));
    coeff->field_14 = 0;
    coeff->iv = 0;
    coeff->field_c = 0;
    coeff->addend = 0;
    coeff->factor = 0;
    Coefficient *head = sub->coefficients;
    sub->coefficients = coeff;
    if (head)
        coeff->next = head;
    return coeff;
}

// @ 0x101a10f0 exact
void DataDependence::DD_ConvertPointerToArray(Tuple *ptr, Tuple *ref, Tuple *loop, Tuple *expr)
{
    ref->subscripts = 0;
    Subscript *index = DD_CreateNPushSubscript(ref);
    index->number = 1;
    index->coefficients = DD_CreateNPushCoeff(index, expr);
    index->coefficients->iv = loop->info->iv;
    Subscript *base = DD_CreateNPushSubscript(ref);
    base->number = 2;
    base->expression = Tuple::Copy(ptr->src, DefaultPool);
    base->field_33 = 1;
}
