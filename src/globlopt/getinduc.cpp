// Allocating an induction-variable record for a symbol and tuple.
struct tagSYM;
class Tuple;

struct _induct {
    tagSYM *sym;                                   // 0
    Tuple *tuple;                                  // 4
    unsigned field_8;                              // 8
    tagSYM *field_c;                               // 0xc
};

char *__fastcall getmem(unsigned kind, unsigned size);

// @ 0x101af120 exact
_induct *__fastcall LoptGetInduc(tagSYM *sym, Tuple *t, unsigned long a, tagSYM *b)
{
    _induct *p = (_induct *)getmem(6, 0x14);
    p->sym = sym;
    p->tuple = t;
    p->field_8 = a;
    p->field_c = b;
    return p;
}
