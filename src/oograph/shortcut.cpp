enum CorElementType { ELEMENT_TYPE_END };
struct tagOOHASH;
struct tagOONODE {
    char field_0[0x30];
    unsigned char kind;
    char field_31[3];
    unsigned char flags_34;
};
tagOONODE *ooFindType(tagOOHASH *hash, unsigned token);

// The element type of a class that has a shorter form in signatures.
// @ 0x1013e840 forced 0,1,2,4,3
int ooTypeHasShortcut(tagOOHASH *hash, unsigned token, CorElementType *type)
{
    if ((token & 0xff000000) != 0x1b000000) {
        tagOONODE *node = ooFindType(hash, token);
        if (node->flags_34 & 4) {
            *type = (CorElementType)node->kind;
            return 1;
        }
    }
    return 0;
}
