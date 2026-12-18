struct tagSYM;
class Tuple {
public:
    int field_0;
    Tuple *next;
    char field_8[0x1c];
    tagSYM *sym;
    char field_28[4];
    Tuple *parameters;
    static Tuple *FindNext(Tuple *t, unsigned char kind);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFLOWGRAPH {
    tagBLOCK *blocks;
};
struct tagSYMBOL;
struct tagFUNC {
    int field_0;
    tagSYMBOL *returnSymbol;
    tagFLOWGRAPH *graph;
};
tagSYM *SSGetBESym(tagSYMBOL *sym);

// The number of a parameter, where a returned structure counts as the first. 0 after 253.
// @ 0x1019b580 forced 0,4,5,8,9,6,7,11,12,1,3,2,10
unsigned char WpaGetFormalParamPos(tagFUNC *func, tagSYM *sym)
{
    unsigned char position;
    if (func->returnSymbol) {
        if (SSGetBESym(func->returnSymbol) == sym)
            return 1;
        position = 2;
    } else {
        position = 1;
    }
    Tuple *p = Tuple::FindNext(func->graph->blocks->first, 0x17)->parameters;
    for (;;) {
        if (p->sym == sym)
            return position;
        position++;
        if (position == 0xfe)
            return 0;
        p = p->next;
    }
}
