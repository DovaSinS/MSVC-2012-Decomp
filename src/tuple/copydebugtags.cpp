struct tagSYM;
class Tuple {
    char field_0[0x20];
    unsigned short line;
    unsigned short symbolTag;
public:
    static tagSYM *GetSymbolTag(Tuple *t);
    static void SetSymbolTag(Tuple *t, tagSYM *sym);
    static void CopyDebugTags(Tuple *to, Tuple *from);
};

// Copies the line and the symbol tag of a tuple.
// @ 0x1004d750 forced 0,1,3,2
void Tuple::CopyDebugTags(Tuple *to, Tuple *from)
{
    tagSYM *sym = GetSymbolTag(from);
    if (!sym)
        to->symbolTag = 0;
    else
        SetSymbolTag(to, sym);
    to->line = from->line;
}
